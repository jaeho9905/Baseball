//BS_GameStateBase.cpp

#include "BS_GameStateBase.h"
#include "BS_PlayerController.h"
#include "Kismet/GameplayStatics.h"

void ABS_GameStateBase::MulticastRPCBroadcastLoginMessage_Implementation(const FString& InNameString)
{
	if (HasAuthority() == false)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (IsValid(PC) == true)
		{
			ABS_PlayerController* BSPC = Cast<ABS_PlayerController>(PC);
			if (IsValid(BSPC) == true)
			{
				FString NotificationString = InNameString + TEXT(" has joined the game.");
				BSPC->PrintChatMessageString(NotificationString);
			}
		}
	}
}
