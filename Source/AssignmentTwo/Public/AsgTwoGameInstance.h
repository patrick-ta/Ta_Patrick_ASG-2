#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "AsgTwoGameInstance.generated.h"

UCLASS()
class ASSIGNMENTTWO_API UAsgTwoGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "Score")
	int32 GetHighScore() const;

	UFUNCTION(BlueprintCallable, Category = "Score")
	bool SubmitScore(int32 Score);

private:
	int32 HighScore = 0;
};