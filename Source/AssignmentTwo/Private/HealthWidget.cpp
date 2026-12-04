#include "HealthWidget.h"

#include "AsgTwoGameInstance.h"
#include "AsgTwoGameMode.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "HealthComponent.h"

void UHealthWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	int32 Health = 0;
	if (APawn* Pawn = GetOwningPlayerPawn())
	{
		if (UHealthComponent* HealthComponent = Pawn->FindComponentByClass<UHealthComponent>())
		{
			Health = HealthComponent->GetCurrentHealth();
		}
	}

	if (Health != DisplayedHealth)
	{
		DisplayedHealth = Health;

		if (HealthTextures.IsValidIndex(Health) && HealthTextures[Health])
		{
			HealthImage->SetBrushFromTexture(HealthTextures[Health], true);
		}
	}

	int32 Score = 0;
	if (const AAsgTwoGameMode* GameMode = GetWorld()->GetAuthGameMode<AAsgTwoGameMode>())
	{
		Score = GameMode->GetScore();
	}

	if (ScoreText && Score != DisplayedScore)
	{
		DisplayedScore = Score;
		ScoreText->SetText(FText::FromString(FString::Printf(TEXT("SCORE: %d"), Score)));
	}

	if (HighScoreText)
	{
		int32 HighScore = Score;
		if (const UAsgTwoGameInstance* GameInstance = GetWorld()->GetGameInstance<UAsgTwoGameInstance>())
		{
			HighScore = FMath::Max(HighScore, GameInstance->GetHighScore());
		}

		if (HighScore != DisplayedHighScore)
		{
			DisplayedHighScore = HighScore;
			HighScoreText->SetText(FText::FromString(FString::Printf(TEXT("HIGH SCORE: %d"), HighScore)));
		}
	}
}