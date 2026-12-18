#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Kibble.generated.h"

// Collectible food pellet: +1 point on touch, respawns elsewhere.
// Looks like a small cluster of brown kibble that bobs, spins and glows warmly so it reads from a distance.
UCLASS()
class AKibble : public AActor
{
	GENERATED_BODY()

public:
	AKibble();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void NotifyActorBeginOverlap(AActor* Other) override;

private:
	UPROPERTY(VisibleAnywhere) TObjectPtr<class USphereComponent> Sphere;
	UPROPERTY(VisibleAnywhere) TObjectPtr<class USceneComponent> Visual; // bobs; pellets and glow hang off it
	UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<class UStaticMeshComponent>> Pellets;
	UPROPERTY(VisibleAnywhere) TObjectPtr<class UPointLightComponent> Glow;
	UPROPERTY(VisibleAnywhere) TObjectPtr<class URotatingMovementComponent> Spin;
	float BobPhase = 0.f;
	UPROPERTY(EditDefaultsOnly) TObjectPtr<class USoundBase> PickupSound;
	UPROPERTY(EditDefaultsOnly) TObjectPtr<class UParticleSystem> PickupFX;
};
