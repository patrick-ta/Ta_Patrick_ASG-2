#include "AsgTwoGameInstance.h"

int32 UAsgTwoGameInstance::GetHighScore() const
{
	return HighScore;
}

bool UAsgTwoGameInstance::SubmitScore(int32 Score)
{
	if (Score > HighScore)
	{
		HighScore = Score;
		return true;
	}
	return false;
}