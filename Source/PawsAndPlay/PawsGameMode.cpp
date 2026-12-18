#include "PawsGameMode.h"
#include "Kibble.h"
#include "PawsPlayerController.h"
#include "PawsSaveGame.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "HttpModule.h"
#include "Interfaces/IHttpResponse.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "UObject/ConstructorHelpers.h"

APawsGameMode::APawsGameMode()
{
	static ConstructorHelpers::FClassFinder<APawn> PawnBP(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PawnBP.Succeeded())
	{
		DefaultPawnClass = PawnBP.Class;
	}
	PlayerControllerClass = APawsPlayerController::StaticClass();
}

void APawsGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (const UPawsSaveGame* Save = Cast<UPawsSaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlot, 0)))
	{
		Points = Save->Points;
		PortionsSent = Save->PortionsSent;
	}

	if (AActor* Start = UGameplayStatics::GetActorOfClass(this, APlayerStart::StaticClass()))
	{
		SpawnCenter = Start->GetActorLocation();
	}
	for (int32 i = 0; i < KibbleCount; ++i)
	{
		SpawnKibble();
	}

	Message = TEXT("Mama tanelerini topla, puan kazan!");
	RefreshStatus();
	FTimerHandle StatusTimer;
	GetWorldTimerManager().SetTimer(StatusTimer, this, &APawsGameMode::RefreshStatus, 10.f, true);
}

void APawsGameMode::SpawnKibble()
{
	// Drop a ray from above a random point; spawn where it hits the ground.
	for (int32 Try = 0; Try < 10; ++Try)
	{
		const FVector2D Offset = FMath::RandPointInCircle(SpawnRadius);
		const FVector Top = SpawnCenter + FVector(Offset.X, Offset.Y, 1000.f);
		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(UGameplayStatics::GetPlayerPawn(this, 0));
		// Skip wall tops and other surfaces the player cannot reach (platforms top out well below this).
		if (GetWorld()->LineTraceSingleByChannel(Hit, Top, Top - FVector(0, 0, 3000.f), ECC_Visibility, Params)
			&& Hit.ImpactPoint.Z < SpawnCenter.Z + 250.f)
		{
			GetWorld()->SpawnActor<AKibble>(Hit.ImpactPoint + FVector(0, 0, 50.f), FRotator::ZeroRotator);
			return;
		}
	}
}

bool APawsGameMode::IsAdPlaying() const
{
	return GetWorldTimerManager().IsTimerActive(AdTimer);
}

float APawsGameMode::AdSecondsLeft() const
{
	return GetWorldTimerManager().GetTimerRemaining(AdTimer);
}

void APawsGameMode::WatchAd()
{
	if (IsAdPlaying())
	{
		return;
	}
	const double Now = GetWorld()->GetTimeSeconds();
	if (Now < NextAdTime)
	{
		Message = FString::Printf(TEXT("Yeni reklam %d sn sonra hazır."), FMath::CeilToInt(NextAdTime - Now));
		return;
	}
	// shortcut: simulated ad (timer + overlay), swap for a real ad SDK (AdMob/Unity Ads) on mobile builds.
	GetWorldTimerManager().SetTimer(AdTimer, this, &APawsGameMode::OnAdFinished, AdSeconds, false);
}

void APawsGameMode::OnAdFinished()
{
	Points += AdReward;
	SaveProgress();
	NextAdTime = GetWorld()->GetTimeSeconds() + AdCooldown;
	Message = FString::Printf(TEXT("Reklam için teşekkürler! +%d puan"), AdReward);
}

void APawsGameMode::SaveProgress() const
{
	UPawsSaveGame* Save = NewObject<UPawsSaveGame>();
	Save->Points = Points;
	Save->PortionsSent = PortionsSent;
	UGameplayStatics::SaveGameToSlot(Save, SaveSlot, 0);
}

void APawsGameMode::RequestFeed()
{
	if (bFeedInFlight)
	{
		return;
	}
	if (Points < PointsPerPortion)
	{
		Message = FString::Printf(TEXT("Bir porsiyon için %d puan daha gerekli."), PointsPerPortion - Points);
		return;
	}

	if (FeederUrl.IsEmpty())
	{
		Points -= PointsPerPortion;
		++PortionsSent;
		SaveProgress();
		LastFeedAt = FPlatformTime::Seconds();
		Message = TEXT("[SİMÜLASYON] Mama döküldü! Afiyet olsun.");
		return;
	}

	// The device enforces these limits anyway; checking first just gives the player a clear answer without a round trip.
	if (bFeederOnline && IsDailyLimitReached())
	{
		Message = FString::Printf(TEXT("Bugünün limiti doldu (%d porsiyon). Kap yarın yeniden açılacak. Puanın korundu."), MaxPerDay);
		return;
	}
	if (bFeederOnline && CooldownLeft() > 0)
	{
		Message = FString::Printf(TEXT("Mama kabı dinleniyor: %d sn sonra tekrar dene. Puanın korundu."), CooldownLeft());
		return;
	}

	bFeedInFlight = true;
	Message = TEXT("Mama kabına bağlanılıyor...");

	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Req = FHttpModule::Get().CreateRequest();
	Req->SetURL(FeederUrl + TEXT("/feed"));
	Req->SetVerb(TEXT("POST"));
	Req->SetHeader(TEXT("X-Feeder-Key"), FeederKey);
	Req->SetTimeout(8.f);
	Req->OnProcessRequestComplete().BindWeakLambda(this, [this](FHttpRequestPtr, FHttpResponsePtr Resp, bool bOk)
	{
		bFeedInFlight = false;
		const int32 Code = (bOk && Resp.IsValid()) ? Resp->GetResponseCode() : 0;
		bFeederOnline = Code != 0;
		bStatusKnown = true;
		// 200 and 429 carry the device status, so the HUD updates without waiting for the next poll.
		const bool bHasStatus = (Code == 200 || Code == 429) && ApplyStatusJson(Resp->GetContentAsString());
		// Points are only spent once the device confirms; a failed request costs the player nothing.
		if (Code == 200)
		{
			Points -= PointsPerPortion;
			++PortionsSent;
			SaveProgress();
			LastFeedAt = FPlatformTime::Seconds();
			Message = TEXT("Mama döküldü! Afiyet olsun.");
		}
		else if (Code == 429 && bHasStatus && IsDailyLimitReached())
		{
			Message = FString::Printf(TEXT("Bugünün limiti doldu (%d porsiyon). Kap yarın yeniden açılacak. Puanın korundu."), MaxPerDay);
		}
		else if (Code == 429 && bHasStatus && CooldownLeft() > 0)
		{
			Message = FString::Printf(TEXT("Mama kabı dinleniyor: %d sn sonra tekrar dene. Puanın korundu."), CooldownLeft());
		}
		else if (Code == 429)
		{
			Message = TEXT("Mama kabı şu an dinleniyor. Biraz sonra tekrar dene. Puanın korundu.");
		}
		else if (Code == 401)
		{
			Message = TEXT("Cihaz anahtarı hatalı (FeederKey). Puanın korundu.");
		}
		else
		{
			Message = TEXT("Mama kabına ulaşılamadı. Kap açık ve aynı Wi-Fi'da mı? Puanın korundu.");
		}
		if (!bHasStatus)
		{
			RefreshStatus();
		}
	});
	Req->ProcessRequest();
}

int32 APawsGameMode::CooldownLeft() const
{
	return FMath::Max(0, FMath::CeilToInt(CooldownEndsAt - FPlatformTime::Seconds()));
}

bool APawsGameMode::ApplyStatusJson(const FString& Body)
{
	TSharedPtr<FJsonObject> Json;
	if (!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Body), Json) || !Json.IsValid())
	{
		return false;
	}
	PortionsToday = Json->GetIntegerField(TEXT("portionsToday"));
	MaxPerDay = Json->GetIntegerField(TEXT("maxPerDay"));
	CooldownEndsAt = FPlatformTime::Seconds() + Json->GetIntegerField(TEXT("cooldownLeft"));
	return true;
}

FString APawsGameMode::GetFeederInfo() const
{
	if (IsSimulation())
	{
		return TEXT("Cihaz: SİMÜLASYON modu\n(donanım bağlı değil)");
	}
	if (!bStatusKnown)
	{
		return TEXT("Cihaz: bağlanılıyor...");
	}
	if (!bFeederOnline)
	{
		return TEXT("Cihaz: ÇEVRİMDIŞI\nPuanın güvende, kap açılınca devam");
	}
	FString Info = FString::Printf(TEXT("Cihaz: ÇEVRİMİÇİ\nBugün %d / %d porsiyon\n"), PortionsToday, MaxPerDay);
	if (IsDailyLimitReached())
	{
		Info += TEXT("Günlük limit doldu");
	}
	else if (CooldownLeft() > 0)
	{
		Info += FString::Printf(TEXT("Hazır olmasına: %d sn"), CooldownLeft());
	}
	else
	{
		Info += TEXT("Mama dökmeye hazır");
	}
	return Info;
}

void APawsGameMode::RefreshStatus()
{
	if (IsSimulation())
	{
		bFeederOnline = false;
		return;
	}

	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Req = FHttpModule::Get().CreateRequest();
	Req->SetURL(FeederUrl + TEXT("/status"));
	Req->SetVerb(TEXT("GET"));
	Req->SetTimeout(5.f);
	Req->OnProcessRequestComplete().BindWeakLambda(this, [this](FHttpRequestPtr, FHttpResponsePtr Resp, bool bOk)
	{
		bStatusKnown = true;
		bFeederOnline = bOk && Resp.IsValid() && Resp->GetResponseCode() == 200
			&& ApplyStatusJson(Resp->GetContentAsString());
	});
	Req->ProcessRequest();
}
