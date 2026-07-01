// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_PlayerLocationIFSeen.h"
#include "BehaviorTree/BlackboardComponent.h"

#include "AICharacter.h"
#include "ShooterAI.h"

UBTService_PlayerLocationIFSeen::UBTService_PlayerLocationIFSeen()
{
    NodeName = TEXT("PlayerLocationIFSeen");
}


void UBTService_PlayerLocationIFSeen::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
    //检查控制器安全
    AShooterAI* OwnerController = Cast<AShooterAI>(OwnerComp.GetOwner());
    if (!OwnerController) return;
    //获取相关变量
    AEndCppCharacter* Player = OwnerController->PlayerCharacter;
    AAICharacter* AICaptain = OwnerController->MyCharacter;
	UBlackboardComponent* MyBlackBoard = OwnerController->GetBlackboardComponent();
    if (!AICaptain || !Player || !MyBlackBoard) 
    {
        // 如果没找到玩家，清除黑板上的玩家位置并清除焦点
        if (MyBlackBoard)
        {
            MyBlackBoard->ClearValue(GetSelectedBlackboardKey());
        }
        OwnerController->ClearFocus(EAIFocusPriority::Gameplay);
        return; 
    }
    // 获取敌人身体的正前方朝向
    FVector AIForward = AICaptain->GetActorForwardVector();
    // 计算从敌人指向玩家的方向向量 (前面已经检查过 Player 和 AICaptain，此处绝对安全)
    FVector ToPlayer = (Player->GetActorLocation() - AICaptain->GetActorLocation()).GetSafeNormal();
    // 计算点乘结果
    float DotResult = FVector::DotProduct(AIForward, ToPlayer);
    // 225 度视角判定
    bool bPlayerInEnemyFOV = DotResult > -0.382f;
	
	if (AICaptain->Health<AICaptain->MaxHealth)
	{
		IsHurt = true;
	}
    if (bPlayerInEnemyFOV||IsHurt)
    {
       //确保玩家活着并且在视线内
       if (OwnerController->LineOfSightTo(Player) && Player->IsAlive)
       {
          MyBlackBoard->SetValueAsVector(GetSelectedBlackboardKey(), 
          	Player->GetActorLocation());
          OwnerController->SetFocus(Player);
       }
       else
       {
          MyBlackBoard->ClearValue(GetSelectedBlackboardKey());
          OwnerController->ClearFocus(EAIFocusPriority::Gameplay);
       }
    }
    else
    {
       // 如果玩家不在视野扇形内，也应该清除数据
       MyBlackBoard->ClearValue(GetSelectedBlackboardKey());
       OwnerController->ClearFocus(EAIFocusPriority::Gameplay);
    }
	
}

