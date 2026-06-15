// BS_PlayerController.cpp
#include "BS_PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Baseball.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "GM_GameModeBase.h"
#include "BS_PlayerState.h"
#include "Net/UnrealNetwork.h"
ABS_PlayerController::ABS_PlayerController()
{
	bReplicates = true;
}
void ABS_PlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController() == false)
	{
		return;
	}

	FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);

	if (IsValid(ChatInputWidgetClass) == true)
	{
		ChatInputWidgetInstance = CreateWidget<UBaseBallInput>(this, ChatInputWidgetClass);
		if (IsValid(ChatInputWidgetInstance) == true)
		{
			ChatInputWidgetInstance->AddToViewport();
		}
	}

	if (IsValid(NotificationTextWidgetClass) == true)
	{
		NotificationTextWidgetInstance = CreateWidget<UUserWidget>(this, NotificationTextWidgetClass);
		if (IsValid(NotificationTextWidgetInstance) == true)
		{
			NotificationTextWidgetInstance->AddToViewport();
		}
	}
}

void ABS_PlayerController::SetChatMessageString(const FString& InChatMessageString)
{
	ChatMessageString = InChatMessageString;
	if (IsLocalController() == true)
	{
		ServerRPCPrintChatMessageString(InChatMessageString);
	}
}

void ABS_PlayerController::PrintChatMessageString(const FString& InChatMessageString)
{
	UE_LOG(LogTemp, Error, TEXT("PrintChatMessageString Called: %s"), *InChatMessageString);
	if (IsValid(GEngine))
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Cyan, InChatMessageString);
	}
}

void ABS_PlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, NotificationText);
}

void ABS_PlayerController::ClientRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	PrintChatMessageString(InChatMessageString);
}

void ABS_PlayerController::ServerRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	AGM_GameModeBase* GMGM = GetWorld()->GetAuthGameMode<AGM_GameModeBase>();
	if (IsValid(GMGM) == true)
	{
		GMGM->PrintChatMessageString(this, InChatMessageString);
	}
}
