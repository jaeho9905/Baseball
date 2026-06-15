// BaseballInput.cpp
#include "BaseBallInput.h"
#include "BS_PlayerController.h"

void UBaseBallInput::NativeConstruct()
{
	Super::NativeConstruct();

	if (EditableTextBox_BaseballInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == false)
	{
		EditableTextBox_BaseballInput->OnTextCommitted.AddDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
}

void UBaseBallInput::NativeDestruct()
{
	Super::NativeDestruct();

	if (EditableTextBox_BaseballInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == true)
	{
		EditableTextBox_BaseballInput->OnTextCommitted.RemoveDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
}

void UBaseBallInput::OnChatInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (CommitMethod == ETextCommit::OnEnter)
	{
		APlayerController* OwningPlayerController = GetOwningPlayer();
		if (IsValid(OwningPlayerController) == true)
		{
			ABS_PlayerController* OwningBSPlayerController = Cast<ABS_PlayerController>(OwningPlayerController);
			if (IsValid(OwningBSPlayerController) == true)
			{
				OwningBSPlayerController->SetChatMessageString(Text.ToString());

				EditableTextBox_BaseballInput->SetText(FText());
			}
		}
	}
}
