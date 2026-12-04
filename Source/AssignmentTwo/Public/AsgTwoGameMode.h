#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AsgTwoGameMode.generated.h"

class UUserWidget;
class ASpaceship;

UCLASS()
class ASSIGNMENTTWO_API AAsgTwoGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AAsgTwoGameMode();

	UFUNCTION(BlueprintCallable, Category = "Score")
	void AddScore(int32 Points);

	UFUNCTION(BlueprintPure, Category = "Score")
	int32 GetScore() const;

	UFUNCTION(BlueprintCallable, Category = "GameOver")
	void GameOver();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UUserWidget> HealthWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UUserWidget> GameOverWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spaceship")
	TSubclassOf<ASpaceship> SpaceshipClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spaceship")
	int32 SpaceshipScoreInterval = 1000;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spaceship")
	float SpaceshipPlaneY = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spaceship")
	float SpaceshipSpawnMargin = 100.f;

private:
	void SpawnSpaceship();

	int32 Score = 0;
	int32 NextSpaceshipScore = 0;
	bool bGameOver = false;
};