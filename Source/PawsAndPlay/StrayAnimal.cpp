#include "StrayAnimal.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"

AStrayAnimal::AStrayAnimal()
{
	PrimaryActorTick.bCanEverTick = true;
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetCollisionProfileName(TEXT("BlockAll"));
	RootComponent = Mesh;
}

void AStrayAnimal::BeginPlay()
{
	Super::BeginPlay();
	RestYaw = GetActorRotation().Yaw;
	Phase = FMath::FRandRange(0.f, 2.f * PI);
}

void AStrayAnimal::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Breathing: a slow, slight swell of the body.
	const float T = GetWorld()->GetTimeSeconds();
	const float Breath = 1.f + 0.03f * FMath::Sin(T * 2.2f + Phase);
	Mesh->SetRelativeScale3D(FVector(1.f, Breath, Breath));

	// Look at the player when near, otherwise settle back to the resting direction.
	float TargetYaw = RestYaw;
	if (const APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0))
	{
		const FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
		if (ToPlayer.Size2D() < WatchRadius)
		{
			const float Delta = FMath::FindDeltaAngleDegrees(RestYaw, ToPlayer.Rotation().Yaw);
			TargetYaw = RestYaw + FMath::Clamp(Delta, -MaxTurnDegrees, MaxTurnDegrees);
		}
	}
	const float Yaw = FMath::FixedTurn(GetActorRotation().Yaw, TargetYaw, 90.f * DeltaSeconds);
	SetActorRotation(FRotator(0.f, Yaw, 0.f));
}
