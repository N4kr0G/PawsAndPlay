#include "PawsVolunteerOutfit.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Character.h"
#include "Materials/MaterialInstanceDynamic.h"

namespace
{
	UStaticMeshComponent* AttachPiece(ACharacter* Owner, USkeletalMeshComponent* Body, const TCHAR* MeshPath,
		FName Bone, const FVector& Offset, const FRotator& Rotation)
	{
		UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, MeshPath);
		if (!Mesh || !Body->DoesSocketExist(Bone))
		{
			return nullptr;
		}
		UStaticMeshComponent* Piece = NewObject<UStaticMeshComponent>(Owner);
		Piece->SetStaticMesh(Mesh);
		Piece->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Piece->SetupAttachment(Body, Bone);
		Piece->SetRelativeLocationAndRotation(Offset, Rotation);
		Piece->RegisterComponent();
		return Piece;
	}
}

void UPawsVolunteerOutfit::Apply(ACharacter* Character)
{
	USkeletalMeshComponent* Body = Character ? Character->GetMesh() : nullptr;
	if (!Body)
	{
		return;
	}
	const UPawsVolunteerOutfit* Cfg = GetDefault<UPawsVolunteerOutfit>();

	// Mannequin slot 0 / 1 both expose "Tint".
	const FLinearColor Tints[] = { Cfg->BodyTint, Cfg->AccentTint };
	for (int32 Slot = 0; Slot < FMath::Min(Body->GetNumMaterials(), 2); ++Slot)
	{
		if (UMaterialInstanceDynamic* Mat = Body->CreateDynamicMaterialInstance(Slot))
		{
			Mat->SetVectorParameterValue(TEXT("Tint"), Tints[Slot]);
		}
	}

	AttachPiece(Character, Body, TEXT("/Game/PawsAndPlay/Meshes/SM_VolunteerCap.SM_VolunteerCap"),
		Cfg->CapBone, Cfg->CapOffset, Cfg->CapRotation);
	AttachPiece(Character, Body, TEXT("/Game/PawsAndPlay/Meshes/SM_KibbleBackpack.SM_KibbleBackpack"),
		Cfg->BackpackBone, Cfg->BackpackOffset, Cfg->BackpackRotation);
}
