// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_Clear.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_Clear::UBTTask_Clear()
{
	NodeName = TEXT("Clear");
}

EBTNodeResult::Type UBTTask_Clear::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	 Super::ExecuteTask(OwnerComp, NodeMemory);
	
	UBlackboardComponent * MyBlackboard = OwnerComp.GetBlackboardComponent();
	if (MyBlackboard)
	{
		MyBlackboard->ClearValue(GetSelectedBlackboardKey());
	}
	
	return EBTNodeResult::Succeeded;
}
