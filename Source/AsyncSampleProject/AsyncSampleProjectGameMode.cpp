// Copyright Epic Games, Inc. All Rights Reserved.

#include "AsyncSampleProjectGameMode.h"
#include "AsyncSampleProjectCharacter.h"
#include "UObject/ConstructorHelpers.h"

AAsyncSampleProjectGameMode::AAsyncSampleProjectGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
