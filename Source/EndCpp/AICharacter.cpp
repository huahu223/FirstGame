// Copyright Epic Games, Inc. All Rights Reserved.

#include "AICharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "EndCpp.h"
#include "EndCppGameMode.h"
#include "EndCppPlayerController.h"

// 宏定义：安全打印
#define Log(x) UE_LOG(LogTemp, Warning, TEXT("%s"), *FString(x));


AAICharacter::AAICharacter()
{
    // Set size for collision capsule
    GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
       
    // Don't rotate when the controller rotates. Let that just affect the camera.
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;
}

void AAICharacter::BeginPlay()
{
    Super::BeginPlay();
    
    Health = MaxHealth;
    UpDateHUD();
	
    OnTakeAnyDamage.AddDynamic(this, &AAICharacter::OnTakeDamage);
    //射击AI
    GetMesh()->HideBoneByName("weapon_r", EPhysBodyOp::PBO_None);
    Gun = GetWorld()->SpawnActor<AGun>(GunClass);
    if (Gun)
    {
       Gun->SetOwner(this);
       Gun->AttachToComponent(GetMesh(), 
       	FAttachmentTransformRules::KeepRelativeTransform, TEXT("WeaponSocket"));
       Gun->Controller = GetController();
    }
}

void AAICharacter::Shoot()
{
    if (Gun)
    {
        Gun->PullTrigger();
    }
}

void AAICharacter::UpDateHUD()
{
    AEndCppPlayerController* PlayerController = Cast<AEndCppPlayerController>(GetController());
    if (PlayerController && PlayerController->HUDWidget)
    {
       float NewPercent = (float)Health / MaxHealth;
       if (NewPercent < 0)
       {
          NewPercent = 0;
       }
       PlayerController->HUDWidget->SetHealthBar(NewPercent);
       UE_LOG(LogTemp, Display, TEXT("Health Bar Percent: %f%%"), NewPercent);
    }
}

void AAICharacter::OnTakeDamage(AActor* DamagedActor, float Damage, const class UDamageType* DamageType,
                                      class AController* InstigatedBy, AActor* DamageCauser)
{
    if (IsAlive)
    {
       Health -= Damage;
       UpDateHUD();
       UE_LOG(LogTemp, Display, TEXT("GetHit %f"), Damage);
       if (Health <= 0)
       {
          Health = 0;
          IsAlive = false;
          GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
       	if (GetMesh())
       	{
       		GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
       	}
          DetachFromControllerPendingDestroy();
       }
    }
}