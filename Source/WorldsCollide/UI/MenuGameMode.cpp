#include "UI/MenuGameMode.h"

#include "UI/StartMenuWidget.h"

void AMenuPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalController())
	{
		return;
	}

	UStartMenuWidget* Menu = CreateWidget<UStartMenuWidget>(this, UStartMenuWidget::StaticClass());
	if (!Menu)
	{
		return;
	}
	Menu->AddToViewport();

	SetInputMode(FInputModeUIOnly());
	SetShowMouseCursor(true);
	Menu->FocusStartButton(); // keyboard and gamepad navigation
}

AMenuGameMode::AMenuGameMode()
{
	PlayerControllerClass = AMenuPlayerController::StaticClass();
	DefaultPawnClass = nullptr;
}
