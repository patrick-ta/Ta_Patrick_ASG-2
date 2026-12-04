#include "AsgTwoGameMode.h"

#include "AsgTwoGameInstance.h"
#include "Blueprint/UserWidget.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "ScreenWrapComponent.h"
#include "Spaceship.h"

AAsgTwoGameMode::AAsgTwoGameMode()
{
}

void AAsgTwoGameMode::BeginPlay()
{
	Super::BeginPlay();

	NextSpaceshipScore = SpaceshipScoreInterval;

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

	while (SpaceshipScoreInterval > 0 && Score >= NextSpaceshipScore)
	{
		NextSpaceshipScore += SpaceshipScoreInterval;
		SpawnSpaceship();
	}
}

int32 AAsgTwoGameMode::GetScore() const
{
	return Score;
}

void AAsgTwoGameMode::SpawnSpaceship()
{
	if (!SpaceshipClass || bGameOver)
	{
		return;
	}

	FVector2D Min;
	FVector2D Max;
	if (!UScreenWrapComponent::GetViewBounds(this, SpaceshipPlaneY, Min, Max))
	{
		return;
	}

	const float X = FMath::RandBool() ? Min.X - SpaceshipSpawnMargin : Max.X + SpaceshipSpawnMargin;
	const float CenterZ = (Min.Y + Max.Y) * 0.5f;
	const float HalfZ = (Max.Y - Min.Y) * 0.4f;
	const float Z = FMath::FRandRange(CenterZ - HalfZ, CenterZ + HalfZ);

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	GetWorld()->SpawnActor<ASpaceship>(SpaceshipClass, FVector(X, SpaceshipPlaneY, Z), FRotator::ZeroRotator, Params);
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