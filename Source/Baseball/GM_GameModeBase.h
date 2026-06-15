// GM_GameModeBase.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GM_GameModeBase.generated.h"

class ABS_PlayerController;

UCLASS()
class BASEBALL_API AGM_GameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	virtual void OnPostLogin(AController* NewPlayer) override;

	FString GenerateSecretNumber();

	bool IsGuessNumberString(const FString& InNumberString);

	FString JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString);

	virtual void BeginPlay() override;

	void PrintChatMessageString(ABS_PlayerController* InPC, const FString& InChatMessageString);

	void IncreaseGuessCount(ABS_PlayerController* InChattingPlayerController);

	void ResetGame();

	void JudgeGame(ABS_PlayerController* InChattingPlayerController, int InStrikeCount);

protected:
	FString SecretNumberString;

	TArray<TObjectPtr<ABS_PlayerController>> AllPlayerControllers;
};
