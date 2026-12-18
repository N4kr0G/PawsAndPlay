#include "PawsPlayerController.h"
#include "PawsGameMode.h"
#include "PawsHUDWidget.h"
#include "PawsMenuWidget.h"
#include "PawsVolunteerOutfit.h"
#include "GameFramework/Character.h"
#include "Blueprint/UserWidget.h"

void APawsPlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (!IsLocalController())
	{
		return;
	}

	// Test helpers: -shotafter=N saves a screenshot with UI after N real seconds (Saved/Screenshots);
	// -skipmenu goes straight into play.
	float ShotAfter = 0.f;
	if (FParse::Value(FCommandLine::Get(), TEXT("shotafter="), ShotAfter) && ShotAfter > 0.f)
	{
		FTimerHandle ShotTimer;
		FTimerDelegate Shot = FTimerDelegate::CreateWeakLambda(this, [this]() { ConsoleCommand(TEXT("shot showui")); });
		GetWorldTimerManager().SetTimer(ShotTimer, Shot, ShotAfter, false);
	}
	// -demofeed=N: after N s, grant one portion's points and press [F] (tests the feed path without a keyboard).
	float DemoFeedAfter = 0.f;
	if (FParse::Value(FCommandLine::Get(), TEXT("demofeed="), DemoFeedAfter) && DemoFeedAfter > 0.f)
	{
		FTimerHandle FeedTimer;
		FTimerDelegate Feed = FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			if (APawsGameMode* G = GM())
			{
				G->AddPoints(G->PointsPerPortion);
				G->RequestFeed();
			}
		});
		GetWorldTimerManager().SetTimer(FeedTimer, Feed, DemoFeedAfter, false);
	}
	if (FParse::Param(FCommandLine::Get(), TEXT("skipmenu")))
	{
		StartGame();
		return;
	}

	// The level waits paused behind the start menu until the player presses Oyna.
	Menu =CreateWidget<UPawsMenuWidget>(this, UPawsMenuWidget::StaticClass());
	Menu->OnPlay.BindUObject(this, &APawsPlayerController::StartGame);
	Menu->SetIsFocusable(true);
	Menu->AddToViewport(10);
	SetPause(true);
	FInputModeUIOnly Mode;
	Mode.SetWidgetToFocus(Menu->TakeWidget());
	SetInputMode(Mode);
	SetShowMouseCursor(true);
}

void APawsPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	UPawsVolunteerOutfit::Apply(Cast<ACharacter>(InPawn));
}

void APawsPlayerController::StartGame()
{
	if (Menu)
	{
		Menu->RemoveFromParent();
		Menu = nullptr;
	}
	SetPause(false);
	SetInputMode(FInputModeGameOnly());
	SetShowMouseCursor(false);
	CreateWidget<UPawsHUDWidget>(this, UPawsHUDWidget::StaticClass())->AddToViewport();
}

void APawsPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	InputComponent->BindKey(EKeys::E, IE_Pressed, this, &APawsPlayerController::OnWatchAd);
	InputComponent->BindKey(EKeys::F, IE_Pressed, this, &APawsPlayerController::OnFeed);
}

APawsGameMode* APawsPlayerController::GM() const
{
	return GetWorld()->GetAuthGameMode<APawsGameMode>();
}

void APawsPlayerController::OnWatchAd()
{
	if (APawsGameMode* G = GM()) G->WatchAd();
}

void APawsPlayerController::OnFeed()
{
	if (APawsGameMode* G = GM()) G->RequestFeed();
}
