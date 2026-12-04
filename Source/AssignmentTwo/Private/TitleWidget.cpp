#include "TitleWidget.h"

#include "AsgTwoGameInstance.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

void UTitleWidget::NativeConstruct()
{
	Super::NativeConstruct();

	PlayButton->OnClicked.AddDynamic(this, &UTitleWidget::OnPlayClicked);

	if (QuitButton)
	{
		QuitButton->OnClicked.AddDynamic(this, &UTitleWidget::OnQuitClicked);
	}

	if (HighScoreText)
	{
		if (const UAsgTwoGameInstance* GameInstance = GetWorld()->GetGameInstance<UAsgTwoGameInstance>())
		{
			HighScoreText->SetText(FText::FromString(FString::Printf(TEXT("HIGH SCORE: %d"), GameInstance->GetHighScore())));
		}
	}
}

void UTitleWidget::OnPlayClicked()
{
	UGameplayStatics::OpenLevelBySoftObjectPtr(this, GameLevel);
}

void UTitleWidget::OnQuitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}