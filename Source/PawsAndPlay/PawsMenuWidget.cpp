#include "PawsMenuWidget.h"
#include "PawsGameMode.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/WidgetSwitcher.h"
#include "Kismet/KismetSystemLibrary.h"

namespace
{
	const FLinearColor Cream(1.f, 0.95f, 0.85f);
	const FLinearColor Orange(1.f, 0.55f, 0.15f);
	const FLinearColor Dark(0.08f, 0.05f, 0.03f);
}

UTextBlock* UPawsMenuWidget::MakeText(int32 Size, const FLinearColor& Color, const FString& Str)
{
	UTextBlock* T = WidgetTree->ConstructWidget<UTextBlock>();
	FSlateFontInfo Font = T->GetFont();
	Font.Size = Size;
	T->SetFont(Font);
	T->SetColorAndOpacity(Color);
	T->SetShadowOffset(FVector2D(1.f, 1.f));
	T->SetText(FText::FromString(Str));
	return T;
}

UButton* UPawsMenuWidget::MakeButton(const FString& Label, UVerticalBox* Parent)
{
	UButton* B = WidgetTree->ConstructWidget<UButton>();
	B->SetBackgroundColor(Orange);
	UTextBlock* T = MakeText(22, Dark, Label);
	T->SetShadowOffset(FVector2D::ZeroVector);
	T->SetJustification(ETextJustify::Center);
	B->SetContent(T);
	UVerticalBoxSlot* S = Parent->AddChildToVerticalBox(B);
	S->SetPadding(FMargin(0.f, 8.f));
	S->SetHorizontalAlignment(HAlign_Fill);
	return B;
}

UWidget* UPawsMenuWidget::BuildTitlePage()
{
	UVerticalBox* Box = WidgetTree->ConstructWidget<UVerticalBox>();

	UTextBlock* Title = MakeText(64, Orange, TEXT("PAWS & PLAY"));
	Title->SetJustification(ETextJustify::Center);
	Box->AddChildToVerticalBox(Title);

	UTextBlock* Sub = MakeText(18, Cream, TEXT("Oyna, puan topla, gerçek bir mama kabından\nsokak hayvanlarına mama dök."));
	Sub->SetJustification(ETextJustify::Center);
	Box->AddChildToVerticalBox(Sub)->SetPadding(FMargin(0.f, 8.f, 0.f, 32.f));

	MakeButton(TEXT("Oyna"), Box)->OnClicked.AddDynamic(this, &UPawsMenuWidget::HandlePlay);
	MakeButton(TEXT("Nasıl Oynanır"), Box)->OnClicked.AddDynamic(this, &UPawsMenuWidget::HandleHowTo);
	MakeButton(TEXT("Çıkış"), Box)->OnClicked.AddDynamic(this, &UPawsMenuWidget::HandleQuit);
	return Box;
}

UWidget* UPawsMenuWidget::BuildHowToPage()
{
	// Numbers come from the game mode config so the page never disagrees with the rules in play.
	const APawsGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<APawsGameMode>() : nullptr;
	const int32 Cost = GM ? GM->PointsPerPortion : 10;
	const int32 AdReward = GM ? GM->AdReward : 5;
	const int32 AdCooldown = GM ? FMath::RoundToInt(GM->AdCooldown) : 30;

	UVerticalBox* Box = WidgetTree->ConstructWidget<UVerticalBox>();

	UTextBlock* Title = MakeText(40, Orange, TEXT("Nasıl Oynanır"));
	Title->SetJustification(ETextJustify::Center);
	Box->AddChildToVerticalBox(Title)->SetPadding(FMargin(0.f, 0.f, 0.f, 16.f));

	const FString Body = FString::Printf(TEXT(
		"AMAÇ\n"
		"Mama Puanı topla ve harca. Her porsiyon, uzaktaki gerçek bir\n"
		"mama kabından bir hayvana mama olarak düşer.\n\n"
		"PUAN KAZAN\n"
		"•  Sahnedeki mama tanelerini topla: +1 puan\n"
		"•  [E] ile reklam izle: +%d puan (%d sn'de bir)\n\n"
		"MAMA DÖK\n"
		"•  %d puana ulaşınca [F] ile 1 porsiyon dök.\n"
		"•  Puan yalnızca kap mamayı dökerse düşer. Bağlantı yoksa\n"
		"   ya da kap beklemedeyse puanın korunur.\n"
		"•  Kap, hayvanın sağlığı için porsiyonlar arasında bekler\n"
		"   ve günlük bir sınırı vardır.\n\n"
		"KAP DURUMU (sağ üst)\n"
		"•  Yeşil: kap bağlı ya da SİMÜLASYON modunda.\n"
		"•  Kırmızı ÇEVRİMDIŞI: kaba ulaşılamıyor, puan harcanmaz.\n\n"
		"TUŞLAR\n"
		"[WASD] Gez   [Fare] Kamera   [Boşluk] Zıpla   [E] Reklam   [F] Mama dök"),
		AdReward, AdCooldown, Cost);
	Box->AddChildToVerticalBox(MakeText(17, Cream, Body))->SetPadding(FMargin(0.f, 0.f, 0.f, 24.f));

	MakeButton(TEXT("Geri"), Box)->OnClicked.AddDynamic(this, &UPawsMenuWidget::HandleBack);
	return Box;
}

TSharedRef<SWidget> UPawsMenuWidget::RebuildWidget()
{
	if (WidgetTree && !WidgetTree->RootWidget)
	{
		UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>();
		WidgetTree->RootWidget = Root;

		Pages = WidgetTree->ConstructWidget<UWidgetSwitcher>();
		Pages->AddChild(BuildTitlePage());
		Pages->AddChild(BuildHowToPage());

		USizeBox* Width = WidgetTree->ConstructWidget<USizeBox>();
		Width->SetWidthOverride(640.f);
		Width->SetContent(Pages);

		// Dimmed full-screen backdrop; the level stays faintly visible behind the menu.
		UBorder* Backdrop = WidgetTree->ConstructWidget<UBorder>();
		Backdrop->SetBrushColor(FLinearColor(0.05f, 0.03f, 0.02f, 0.8f));
		Backdrop->SetHorizontalAlignment(HAlign_Center);
		Backdrop->SetVerticalAlignment(VAlign_Center);
		Backdrop->SetContent(Width);

		UCanvasPanelSlot* S = Root->AddChildToCanvas(Backdrop);
		S->SetAnchors(FAnchors(0.f, 0.f, 1.f, 1.f));
		S->SetOffsets(FMargin(0.f));
	}
	return Super::RebuildWidget();
}

void UPawsMenuWidget::HandlePlay()
{
	OnPlay.ExecuteIfBound();
}

void UPawsMenuWidget::HandleHowTo()
{
	Pages->SetActiveWidgetIndex(1);
}

void UPawsMenuWidget::HandleBack()
{
	Pages->SetActiveWidgetIndex(0);
}

void UPawsMenuWidget::HandleQuit()
{
	UKismetSystemLibrary::QuitGame(GetWorld(), GetOwningPlayer(), EQuitPreference::Quit, false);
}
