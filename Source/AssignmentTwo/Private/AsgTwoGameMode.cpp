#include "AsgTwoGameMode.h"

#include "AsgTwoGameInstance.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

AAsgTwoGameMode::AAsgTwoGameMode()
{
}

void AAsgTwoGameMode::BeginPlay()
{
	Super::BeginPlay();

	UKismetSystemLibrary::ExecuteConsoleCommand(this, TEXT("viewmode unlit"));

	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (PC)
	{
		// Reset input mode back to game — the title screen sets UIOnly + mouse cursor,
		// and those settings persist on the PlayerController across a level transition.
		PC->SetInputMode(FInputModeGameOnly());
		PC->SetShowMouseCursor(false);

		if (HealthWidgetClass)
		{
			if (UUserWidget* Widget = CreateWidget<UUserWidget>(PC, HealthWidgetClass))
			{
				Widget->AddToViewport();
			}
		}
	}
}

void AAsgTwoGameMode::AddScore(int32 Points)
{
	Score += Points;
}

int32 AAsgTwoGameMode::GetScore() const
{
	return Score;
}

void AAsgTwoGameMode::GameOver()
{
	if (bGameOver)
	{
		return;
	}
	bGameOver = true;

	if (UAsgTwoGameInstance* GameInstance = GetGameInstance<UAsgTwoGameInstance>())
	{
		GameInstance->SubmitScore(Score);
	}

	if (!GameOverWidgetClass)
	{
		return;
	}

	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (!PC)
	{
		return;
	}

	if (UUserWidget* Widget = CreateWidget<UUserWidget>(PC, GameOverWidgetClass))
	{
		Widget->AddToViewport();
	}

	PC->SetInputMode(FInputModeUIOnly());
	PC->SetShowMouseCursor(true);
}