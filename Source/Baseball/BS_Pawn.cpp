// Fill out your copyright notice in the Description page of Project Settings.


#include "BS_Pawn.h"
#include "Baseball.h"

void ABS_Pawn::BeginPlay()
{
	Super::BeginPlay();

	FString NetRoleString = BaseballFunctionLibrary::GetRoleString(this);
	FString CombinedString = FString::Printf(TEXT("CXPawn::BeginPlay() %s [%s]"), *BaseballFunctionLibrary::GetNetModeString(this), *NetRoleString);
	BaseballFunctionLibrary::MyPrintString(this, CombinedString, 10.f);
}

void ABS_Pawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	FString NetRoleString = BaseballFunctionLibrary::GetRoleString(this);
	FString CombinedString = FString::Printf(TEXT("CXPawn::PossessedBy() %s [%s]"), *BaseballFunctionLibrary::GetNetModeString(this), *NetRoleString);
	BaseballFunctionLibrary::MyPrintString(this, CombinedString, 10.f);
}
