// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "Gun.h"
#include "AICharacter.generated.h"

class USpringArmComponent;
class UInputAction;

struct FInputActionValue;

UCLASS(abstract)
class AAICharacter : public ACharacter
{
    GENERATED_BODY()
    
protected:
    
    virtual void BeginPlay() override;

public:

    /** Constructor */
    AAICharacter();    
    
    void Shoot();
    
    UPROPERTY(EditAnywhere)
    TSubclassOf<AGun> GunClass;
    
    UPROPERTY(EditAnywhere)
    int32 MaxHealth = 100.0f;
    
    int32 Health;
    
    UPROPERTY(BlueprintReadOnly)
    bool IsAlive = true;
    
    UPROPERTY()
    AGun* Gun;
    
    void UpDateHUD();  

    UFUNCTION()
    void OnTakeDamage(AActor* DamagedActor, float Damage, 
    const class UDamageType* DamageType, class AController* InstigatedBy, AActor* DamageCauser);
    
};