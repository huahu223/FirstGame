// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactable.h"
#include "Components/WidgetComponent.h"
#include "AmmoBox.generated.h"
class AEndCppCharacter;
UCLASS()
class ENDCPP_API AAmmoBox : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AAmmoBox();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	virtual void Interact_Implementation(AEndCppCharacter* Interactor) override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* SceneRoot;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon|Interact")
	UWidgetComponent* InteractWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon|Interact")
	USoundBase* AmmoBoxSound;
	
	virtual void Focus_Implementation() override;
	virtual void Unfocus_Implementation() override;
};
