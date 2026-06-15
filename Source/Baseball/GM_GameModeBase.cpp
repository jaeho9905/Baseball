#include "GM_GameModeBase.h"
#include "BS_PlayerController.h"
#include "EngineUtils.h"
#include "BS_GameStateBase.h"
#include "BS_PlayerState.h"

void AGM_GameModeBase::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);

	UE_LOG(LogTemp, Error, TEXT("OnPostLogin Called! Secret: %s"), *SecretNumberString);

	ABS_PlayerController* BS_PlayerController = Cast<ABS_PlayerController>(NewPlayer);
	if (IsValid(BS_PlayerController) == true)
	{
		BS_PlayerController->NotificationText = FText::FromString(TEXT("Connected to the game server."));
		AllPlayerControllers.Add(BS_PlayerController);

		ABS_PlayerState* BSPS = BS_PlayerController->GetPlayerState<ABS_PlayerState>();
		if (IsValid(BSPS) == true)
		{
			BSPS->PlayerNameString = TEXT("Player") + FString::FromInt(AllPlayerControllers.Num());

			ABS_GameStateBase* BS_GameStateBase = GetGameState<ABS_GameStateBase>();
			UE_LOG(LogTemp, Error, TEXT("OnPostLogin - BSPS Valid: %s"), IsValid(BSPS) ? TEXT("YES") : TEXT("NO"));
			if (IsValid(BS_GameStateBase) == true)
			{
				BS_GameStateBase->MulticastRPCBroadcastLoginMessage(BSPS->PlayerNameString);
				UE_LOG(LogTemp, Error, TEXT("OnPostLogin - PlayerName set: %s"), *BSPS->PlayerNameString);
			}
		}
	}
}

void AGM_GameModeBase::BeginPlay()
{
	Super::BeginPlay();

	SecretNumberString = GenerateSecretNumber();
	UE_LOG(LogTemp, Error, TEXT("%s"), *SecretNumberString);
}

void AGM_GameModeBase::PrintChatMessageString(ABS_PlayerController* InChattingPlayerController, const FString& InChatMessageString)
{
	ABS_PlayerState* BSPS = InChattingPlayerController->GetPlayerState<ABS_PlayerState>();
	FString PlayerInfoString;
	UE_LOG(LogTemp, Error, TEXT("PrintChat - PC Valid: %s, BSPS Valid: %s"),
		IsValid(InChattingPlayerController) ? TEXT("YES") : TEXT("NO"),
		IsValid(BSPS) ? TEXT("YES") : TEXT("NO"));
	if (IsValid(BSPS) == true)
	{
		PlayerInfoString = BSPS->GetPlayerInfoString();
	}
	else
	{
		PlayerInfoString = TEXT("Unknown");
	}
	
	FString GuessNumberString = InChatMessageString;
	if (IsGuessNumberString(GuessNumberString) == true)
	{
		FString JudgeResultString = JudgeResult(SecretNumberString, GuessNumberString);
		IncreaseGuessCount(InChattingPlayerController);
		if (IsValid(BSPS) == true)
		{
			PlayerInfoString = BSPS->GetPlayerInfoString();
		}
		FString CombinedMessageString = PlayerInfoString + TEXT(": ") + InChatMessageString + TEXT(" -> ") + JudgeResultString;
		for (TActorIterator<ABS_PlayerController> It(GetWorld()); It; ++It)
		{
			ABS_PlayerController* BS_PlayerController = *It;
			if (IsValid(BS_PlayerController) == true)
			{
				BS_PlayerController->ClientRPCPrintChatMessageString(CombinedMessageString);
			}
		}
		int32 StrikeCount = 0;
		for (int32 i = 0; i < 3; ++i)
		{
			if (SecretNumberString[i] == GuessNumberString[i])
				StrikeCount++;
		}
		JudgeGame(InChattingPlayerController, StrikeCount);
	}
	else
	{
		FString CombinedMessageString = PlayerInfoString + TEXT(": ") + InChatMessageString;
		for (TActorIterator<ABS_PlayerController> It(GetWorld()); It; ++It)
		{
			ABS_PlayerController* BS_PlayerController = *It;
			if (IsValid(BS_PlayerController) == true)
			{
				BS_PlayerController->ClientRPCPrintChatMessageString(CombinedMessageString);
			}
		}
		InChattingPlayerController->ClientRPCPrintChatMessageString(TEXT("Please re-enter. (3 digits, no duplicates, no zeros)"));
	}
}

void AGM_GameModeBase::IncreaseGuessCount(ABS_PlayerController* InChattingPlayerController)
{
	ABS_PlayerState* CXPS = InChattingPlayerController->GetPlayerState<ABS_PlayerState>();
	if (IsValid(CXPS) == true)
	{
		CXPS->CurrentGuessCount++;
	}
}

void AGM_GameModeBase::ResetGame()
{
	SecretNumberString = GenerateSecretNumber();

	for (const auto& CXPlayerController : AllPlayerControllers)
	{
		ABS_PlayerState* BSPS = CXPlayerController->GetPlayerState<ABS_PlayerState>();
		if (IsValid(BSPS) == true)
		{
			BSPS->CurrentGuessCount = 0;
		}
	}
}

void AGM_GameModeBase::JudgeGame(ABS_PlayerController* InChattingPlayerController, int InStrikeCount)
{
	if (3 == InStrikeCount)
	{
		ABS_PlayerState* BSPS = InChattingPlayerController->GetPlayerState<ABS_PlayerState>();
		if (IsValid(BSPS) == true)
		{
			FString CombinedMessageString = BSPS->PlayerNameString + TEXT(" has won the game.");
			for (const auto& CXPlayerController : AllPlayerControllers)
			{
				CXPlayerController->NotificationText = FText::FromString(CombinedMessageString);
			}
		}
		ResetGame();
	}
	else
	{
		bool bIsDraw = true;
		for (const auto& CXPlayerController : AllPlayerControllers)
		{
			ABS_PlayerState* BSPS = CXPlayerController->GetPlayerState<ABS_PlayerState>();
			if (IsValid(BSPS) == true)
			{
				if (BSPS->CurrentGuessCount < BSPS->MaxGuessCount)
				{
					bIsDraw = false;
					break;
				}
			}
		}

		if (true == bIsDraw)
		{
			for (const auto& CXPlayerController : AllPlayerControllers)
			{
				CXPlayerController->NotificationText = FText::FromString(TEXT("Draw..."));
			}
			ResetGame();
		}
	}
}

FString AGM_GameModeBase::GenerateSecretNumber()
{
	TArray<int32> Numbers;
	for (int32 i = 1; i <= 9; ++i)
	{
		Numbers.Add(i);
	}

	FMath::RandInit(FDateTime::Now().GetTicks());
	Numbers = Numbers.FilterByPredicate([](int32 Num) { return Num > 0; });

	FString Result;
	for (int32 i = 0; i < 3; ++i)
	{
		int32 Index = FMath::RandRange(0, Numbers.Num() - 1);
		Result.Append(FString::FromInt(Numbers[Index]));
		Numbers.RemoveAt(Index);
	}

	return Result;
}

bool AGM_GameModeBase::IsGuessNumberString(const FString& InNumberString)
{
	bool bCanPlay = false;

	do {
		if (InNumberString.Len() != 3)
		{
			break;
		}

		bool bIsUnique = true;
		TSet<TCHAR> UniqueDigits;
		for (TCHAR C : InNumberString)
		{
			if (FChar::IsDigit(C) == false || C == '0')
			{
				bIsUnique = false;
				break;
			}

			UniqueDigits.Add(C);
		}

		if (bIsUnique == false)
		{
			break;
		}

		bCanPlay = true;

	} while (false);

	return bCanPlay;
}

FString AGM_GameModeBase::JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString)
{
	int32 StrikeCount = 0, BallCount = 0;

	for (int32 i = 0; i < 3; ++i)
	{
		if (InSecretNumberString[i] == InGuessNumberString[i])
		{
			StrikeCount++;
		}
		else
		{
			FString PlayerGuessChar = FString::Printf(TEXT("%c"), InGuessNumberString[i]);
			if (InSecretNumberString.Contains(PlayerGuessChar))
			{
				BallCount++;
			}
		}
	}

	if (StrikeCount == 0 && BallCount == 0)
	{
		return TEXT("OUT");
	}

	return FString::Printf(TEXT("%dS%dB"), StrikeCount, BallCount);
}