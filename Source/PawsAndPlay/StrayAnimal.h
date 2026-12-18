#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StrayAnimal.generated.h"

// A stray cat or dog waiting at the feeding spot. Static low-poly mesh brought to life in code:
// it breathes, and turns to watch the player when they come close.
UCLASS()
class AStrayAnimal : public AActor
{
	GENERATED_BODY()

public:
	AStrayAnimal();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<class UStaticMeshComponent> Mesh;

	UPROPERTY(EditAnywhere) float WatchRadius = 900.f;
	UPROPERTY(EditAnywhere) float MaxTurnDegrees = 75.f;

private:
	float RestYaw = 0.f;
	float Phase = 0.f;
};
