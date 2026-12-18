#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PawsGameMode.generated.h"

// Core loop: collect kibble / watch ad -> earn points -> spend points to dispense a real portion on the ESP32 feeder.
UCLASS(Config=Game)
class APawsGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	APawsGameMode();
	virtual void BeginPlay() override;

	void AddPoints(int32 N) { Points += N; SaveProgress(); }
	void SpawnKibble();
	void WatchAd();
	void RequestFeed();
	void RefreshStatus();

	bool IsAdPlaying() const;
	float AdSecondsLeft() const;

	// Device state from the last /status (or /feed) reply. Cooldown counts down locally between polls.
	int32 CooldownLeft() const;
	bool IsDailyLimitReached() const { return MaxPerDay > 0 && PortionsToday >= MaxPerDay; }
	bool IsSimulation() const { return FeederUrl.IsEmpty(); }
	FString GetFeederInfo() const;

	// Empty FeederUrl = simulation mode (no hardware needed for demos).
	UPROPERTY(Config) FString FeederUrl;
	UPROPERTY(Config) FString FeederKey;
	UPROPERTY(Config) int32 PointsPerPortion = 10;
	UPROPERTY(Config) int32 AdReward = 5;
	UPROPERTY(Config) float AdSeconds = 5.f;
	UPROPERTY(Config) float AdCooldown = 30.f;
	UPROPERTY(Config) int32 KibbleCount = 15;
	UPROPERTY(Config) float SpawnRadius = 1500.f;

	int32 Points = 0;
	int32 PortionsSent = 0;
	bool bFeedInFlight = false;
	bool bFeederOnline = false;
	bool bStatusKnown = false; // false until the first device reply (or failure) arrives
	int32 PortionsToday = 0;
	int32 MaxPerDay = 0;
	FString Message;     // last action feedback
	double LastFeedAt = -1000.0; // FPlatformTime::Seconds() of the last dispensed portion (drives the HUD banner)

private:
	void OnAdFinished();
	bool ApplyStatusJson(const FString& Body);
	double CooldownEndsAt = 0.0; // FPlatformTime::Seconds(): real time, keeps running while the game is paused
	void SaveProgress() const;
	FVector SpawnCenter = FVector::ZeroVector;
	FTimerHandle AdTimer;
	const FString SaveSlot = TEXT("Paws");
	double NextAdTime = 0.0;
};
