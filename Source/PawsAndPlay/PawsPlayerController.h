#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PawsPlayerController.generated.h"

// Shows the start menu, then the HUD and the two action keys: E = watch ad, F = feed.
UCLASS()
class APawsPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void SetupInputComponent() override;

private:
	void OnWatchAd();
	void OnFeed();
	void StartGame();
	class APawsGameMode* GM() const;

	UPROPERTY() TObjectPtr<class UPawsMenuWidget> Menu;
};
