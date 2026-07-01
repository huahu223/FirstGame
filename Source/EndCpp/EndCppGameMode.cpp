// Copyright Epic Games, Inc. All Rights Reserved.

#include "EndCppGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "AICharacter.h"
#include "EndCppCharacter.h"
#include "ShooterAI.h"

AEndCppGameMode::AEndCppGameMode()
{
	// stub
}

void AEndCppGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	AEndCppCharacter * Player = Cast<AEndCppCharacter>
	(UGameplayStatics::GetPlayerPawn(GetWorld(),0));
	TArray<AActor*>ShooterAIAActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AShooterAI::StaticClass(),ShooterAIAActors );
	/*
	for (int  LoopIndex = 0;LoopIndex < ShooterAIAActors.Num();LoopIndex++)
	{
		AActor * AIActors =ShooterAIAActors[LoopIndex];
		AShooterAI * ShooterAI = Cast<AShooterAI>(AIActors);
		if (ShooterAI)
		{
			ShooterAI->SetBehaviorTree(Player);
		}
	}
	*/
	for (AActor * AIActors : ShooterAIAActors)
	{
		AShooterAI * ShooterAI = Cast<AShooterAI>(AIActors);
		if (ShooterAI)
		{
			ShooterAI->SetBehaviorTree(Player);
		}
	}
		
}
