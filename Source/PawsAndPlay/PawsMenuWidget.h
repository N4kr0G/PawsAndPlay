#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PawsMenuWidget.generated.h"

class UButton;
class UTextBlock;
class UVerticalBox;
class UWidgetSwitcher;

DECLARE_DELEGATE(FOnMenuPlay);

// Start menu built in C++ (no widget asset): title page with Oyna / Nasıl Oynanır / Çıkış, and a how-to-play page.
UCLASS()
class UPawsMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	FOnMenuPlay OnPlay;

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;

private:
	UTextBlock* MakeText(int32 Size, const FLinearColor& Color, const FString& Str);
	UButton* MakeButton(const FString& Label, UVerticalBox* Parent);
	UWidget* BuildTitlePage();
	UWidget* BuildHowToPage();

	UFUNCTION() void HandlePlay();
	UFUNCTION() void HandleHowTo();
	UFUNCTION() void HandleBack();
	UFUNCTION() void HandleQuit();

	UPROPERTY() TObjectPtr<UWidgetSwitcher> Pages;
};
