// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "EndCppCharacter.h"
#include "ShooterAI.generated.h"
/**
 * 
 */
UCLASS()
class ENDCPP_API AShooterAI : public AAIController
{
	GENERATED_BODY()
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere)
	UBehaviorTree *BehaviorTree;
public: 
	class AAICharacter* MyCharacter;
	class AEndCppCharacter* PlayerCharacter;

public: 
	void SetBehaviorTree(class AEndCppCharacter* player);
};
