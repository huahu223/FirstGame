// Fill out your copyright notice in the Description page of Project Settings.


#include "ShooterAI.h"
#include "AICharacter.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"

void AShooterAI::BeginPlay()
{
	Super::BeginPlay();
	/*
	APawn * PlayerPawn =  UGameplayStatics::GetPlayerPawn(GetWorld(),0);
	if (PlayerPawn)
	{
		SetFocus(PlayerPawn );
		MoveToActor(PlayerPawn);
	}*/
}

void AShooterAI::SetBehaviorTree(AEndCppCharacter* player)
{
	MyCharacter = Cast<AAICharacter>(GetPawn());
	if (player)
	{
		PlayerCharacter = player;
	}
	RunBehaviorTree(BehaviorTree); 
	UBlackboardComponent *BlackBoard = GetBlackboardComponent();
	if (BlackBoard&&PlayerCharacter)
	{
		//BlackBoard->SetValueAsVector("PlayerLocation", PlayerCharacter->GetActorLocation());
		BlackBoard->SetValueAsVector("StartLocation", MyCharacter ->GetActorLocation());
	}
	
	
}
