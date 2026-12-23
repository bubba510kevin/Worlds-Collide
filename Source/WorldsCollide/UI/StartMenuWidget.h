#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "StartMenuWidget.generated.h"

class UButton;
class UVerticalBox;

/** Start menu with "Start Game" and "Quit", built in C++ so it needs no assets. */
UCLASS()
class WORLDSCOLLIDE_API UStartMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual bool Initialize() override;
	void FocusStartButton();

private:
	UButton* AddButton(UVerticalBox* Column, const FText& Label);

	UFUNCTION()
	void HandleStart();

	UFUNCTION()
	void HandleQuit();

	UPROPERTY()
	TObjectPtr<UButton> StartButton;
};
