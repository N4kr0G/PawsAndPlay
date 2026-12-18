#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "PawsVolunteerOutfit.generated.h"

class ACharacter;

// Dresses the template mannequin as a feeding volunteer: tinted clothes, cap and kibble backpack.
// The mannequin's own animations keep working because the pieces are rigid meshes attached to bones.
// Offsets live in DefaultGame.ini ([/Script/PawsAndPlay.PawsVolunteerOutfit]) so they can be tuned without a rebuild.
UCLASS(Config=Game)
class UPawsVolunteerOutfit : public UObject
{
	GENERATED_BODY()

public:
	static void Apply(ACharacter* Character);

	UPROPERTY(Config) FLinearColor BodyTint = FLinearColor(1.f, 0.45f, 0.12f);
	UPROPERTY(Config) FLinearColor AccentTint = FLinearColor(0.08f, 0.12f, 0.20f);

	UPROPERTY(Config) FName CapBone = TEXT("head");
	UPROPERTY(Config) FVector CapOffset = FVector(12.f, 0.f, 0.f);
	UPROPERTY(Config) FRotator CapRotation = FRotator::ZeroRotator;

	UPROPERTY(Config) FName BackpackBone = TEXT("spine_05");
	UPROPERTY(Config) FVector BackpackOffset = FVector(0.f, -15.f, 0.f);
	UPROPERTY(Config) FRotator BackpackRotation = FRotator::ZeroRotator;
};
