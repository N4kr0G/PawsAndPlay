#include "Kibble.h"
#include "PawsGameMode.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/RotatingMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Particles/ParticleSystem.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	// Three flattened pellets in a small heap.
	const FVector PelletOffsets[] = { FVector(-9.f, -4.f, 0.f), FVector(9.f, -3.f, 0.f), FVector(0.f, 8.f, 7.f) };
	const FVector PelletScale(0.2f, 0.2f, 0.13f);
	const FLinearColor KibbleBrown(0.32f, 0.15f, 0.05f);
}

AKibble::AKibble()
{
	PrimaryActorTick.bCanEverTick = true;

	Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
	Sphere->InitSphereRadius(60.f);
	Sphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	RootComponent = Sphere;

	Visual = CreateDefaultSubobject<USceneComponent>(TEXT("Visual"));
	Visual->SetupAttachment(Sphere);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	for (int32 i = 0; i < UE_ARRAY_COUNT(PelletOffsets); ++i)
	{
		UStaticMeshComponent* P = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("Pellet%d"), i));
		P->SetupAttachment(Visual);
		P->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		P->SetRelativeLocation(PelletOffsets[i]);
		P->SetRelativeScale3D(PelletScale);
		if (MeshAsset.Succeeded())
		{
			P->SetStaticMesh(MeshAsset.Object);
		}
		Pellets.Add(P);
	}

	// Warm, shadowless glow so pellets stand out on the grey floor without costing much.
	Glow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Glow"));
	Glow->SetupAttachment(Visual);
	Glow->SetRelativeLocation(FVector(0.f, 0.f, 25.f));
	Glow->SetIntensity(1500.f);
	Glow->SetAttenuationRadius(220.f);
	Glow->SetLightColor(FLinearColor(1.f, 0.6f, 0.25f));
	Glow->SetCastShadows(false);

	Spin = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("Spin"));
	Spin->RotationRate = FRotator(0.f, 90.f, 0.f);

	static ConstructorHelpers::FObjectFinder<USoundBase> Sound(TEXT("/Engine/VREditor/Sounds/UI/Click_on_Button.Click_on_Button"));
	PickupSound = Sound.Object;
	static ConstructorHelpers::FObjectFinder<UParticleSystem> FX(TEXT("/Game/StarterContent/Particles/P_Sparks.P_Sparks"));
	PickupFX = FX.Object;
}

void AKibble::BeginPlay()
{
	Super::BeginPlay();
	BobPhase = FMath::FRandRange(0.f, 2.f * PI); // pellets don't bob in sync

	static const TCHAR* BaseMaterialPath = TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial");
	if (UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, BaseMaterialPath))
	{
		UMaterialInstanceDynamic* Mat = UMaterialInstanceDynamic::Create(Base, this);
		Mat->SetVectorParameterValue(TEXT("Color"), KibbleBrown);
		for (UStaticMeshComponent* P : Pellets)
		{
			P->SetMaterial(0, Mat);
		}
	}
}

void AKibble::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	const float T = GetWorld()->GetTimeSeconds() * 2.5f + BobPhase;
	Visual->SetRelativeLocation(FVector(0.f, 0.f, 12.f * FMath::Sin(T)));
}

void AKibble::NotifyActorBeginOverlap(AActor* Other)
{
	const APawn* Pawn = Cast<APawn>(Other);
	if (!Pawn || !Pawn->IsPlayerControlled())
	{
		return;
	}
	if (APawsGameMode* GM = GetWorld()->GetAuthGameMode<APawsGameMode>())
	{
		GM->AddPoints(1);
		GM->SpawnKibble();
	}
	if (PickupSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, PickupSound, GetActorLocation());
	}
	if (PickupFX)
	{
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), PickupFX, GetActorLocation(), FRotator::ZeroRotator, FVector(0.5f));
	}
	Destroy();
}
