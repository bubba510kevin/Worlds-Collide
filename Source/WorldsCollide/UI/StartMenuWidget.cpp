#include "UI/StartMenuWidget.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "GameFramework/GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/PackageName.h"

namespace
{
	// Change this to your first level.
	const TCHAR* const GameLevel = TEXT("/Game/Maps/Game");
}

bool UStartMenuWidget::Initialize()
{
	if (!Super::Initialize())
	{
		return false;
	}
	if (!WidgetTree || WidgetTree->RootWidget)
	{
		return true;
	}

	UOverlay* Root = WidgetTree->ConstructWidget<UOverlay>();
	WidgetTree->RootWidget = Root;

	UVerticalBox* Column = WidgetTree->ConstructWidget<UVerticalBox>();
	UOverlaySlot* ColumnSlot = Root->AddChildToOverlay(Column);
	ColumnSlot->SetHorizontalAlignment(HAlign_Center);
	ColumnSlot->SetVerticalAlignment(VAlign_Center);

	UTextBlock* Title = WidgetTree->ConstructWidget<UTextBlock>();
	Title->SetText(FText::FromString(TEXT("Worlds Collide")));
	Column->AddChildToVerticalBox(Title)->SetHorizontalAlignment(HAlign_Center);

	StartButton = AddButton(Column, FText::FromString(TEXT("Start Game")));
	StartButton->OnClicked.AddDynamic(this, &UStartMenuWidget::HandleStart);

	UButton* QuitButton = AddButton(Column, FText::FromString(TEXT("Quit")));
	QuitButton->OnClicked.AddDynamic(this, &UStartMenuWidget::HandleQuit);

	return true;
}

UButton* UStartMenuWidget::AddButton(UVerticalBox* Column, const FText& Label)
{
	UButton* Button = WidgetTree->ConstructWidget<UButton>();

	UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>();
	Text->SetText(Label);
	Text->SetColorAndOpacity(FSlateColor(FLinearColor::Black));
	Button->AddChild(Text);

	Column->AddChildToVerticalBox(Button)->SetPadding(FMargin(0.f, 12.f, 0.f, 0.f));
	return Button;
}

void UStartMenuWidget::FocusStartButton()
{
	if (StartButton)
	{
		StartButton->SetKeyboardFocus();
	}
}

void UStartMenuWidget::HandleStart()
{
	if (!FPackageName::DoesPackageExist(GameLevel))
	{
		UE_LOG(LogTemp, Warning, TEXT("Start Game: level %s does not exist yet."), GameLevel);
		return;
	}
	// Override the game mode, otherwise the game level would open the menu again.
	const FString Options = FString::Printf(TEXT("game=%s"), *AGameModeBase::StaticClass()->GetPathName());
	UGameplayStatics::OpenLevel(this, FName(GameLevel), true, Options);
}

void UStartMenuWidget::HandleQuit()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}
