// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"

#include "Gun.h"
#include "EndCppCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  A simple player-controllable third person character
 *  Implements a controllable orbiting camera
 */
UCLASS(abstract)
class AEndCppCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	* Follow camera 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	*/
protected:

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MouseLookAction;
	
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* ShootAction;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* RunAction;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* AimAction;
	
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* ReloadAction;
	
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* SqautAction;
	
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* PrimaryWeaponAction;
	
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction*  SecondaryWeaponAction;
	
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction*  DropAction;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction*  PickAction;
	
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction*  ChangeFireModeAction;
public:

	/** Constructor */
	AEndCppCharacter();	

protected:

	/** Initialize input action bindings */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);
	
	bool bWantsToSquat = false;

public:

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles look inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoLook(float Yaw, float Pitch);

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();
	
	void Reload();
	void Shoot();
	void Sqaut();
	void StopSqaut();
	void StartRun();
	void StopRun();
	void StartAim();
	void StopAim();
	void SwitchToPrimaryWeapon();
	void SwitchToSecondaryWeapon();
	void Drop();
	void Interact();
	void FireMode();
	//显示物体
	UPROPERTY()
	AActor* FocusedInteractActor = nullptr;
	void CheckInteractFocus();
	
	UPROPERTY(BlueprintReadOnly)
	bool IsRun = false;
	UPROPERTY(BlueprintReadOnly)
	bool IsAim = false;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<AGun>GunClass;
	
	UPROPERTY(EditAnywhere, Category = "Weapon")
	TSubclassOf<AGun> SecondaryGunClass;

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void PickUpWeapon(AGun* NewWeapon);

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void DropCurrentWeapon();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void SwitchWeapon(int32 NewWeaponSlot);
	
	UFUNCTION()
	void OnTakeDamage(AActor* DamagedActor, float Damage, const class UDamageType* DamageType, class AController*
		InstigatedBy, AActor* DamageCauser);
	
	float MaxHealth = 100.0f;
	
	float Health;
	float StandMeshZ ;
public:
	UPROPERTY(BlueprintReadOnly)
	bool IsAlive = true;
	
	void UpDateHUD();

	// 计时器句柄，用来管理循环开火
	FTimerHandle FireTimerHandle;

	// 拆分成两个新函数：按键按下 和 按键松开
	void StartShoot();
	void StopShoot();
	
	void ShowHitMarker(bool bHeadShot);
	
protected:
	UPROPERTY(EditAnywhere, Category = "Combat")
	FName HeadBoneName = TEXT("Head");
	
	UPROPERTY()
	UCameraComponent* FirstPersonCamera;
	UPROPERTY(EditAnywhere, Category = "Combat")
	float DefaultFOV = 100.0f;
	UPROPERTY(EditAnywhere, Category = "Combat")
	float AimFOV = 75.0f;
	
	// 记录玩家的手指是否正按在奔跑键上
	bool bWantsToRun = false;
	bool IsInAirState = false;
	void UpdateMovementState();
	
	virtual void Landed(const FHitResult& Hit) override;
public:	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float BaseSensitivity = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AimSensitivity = 0.5f;
	
	UPROPERTY()
	AGun* PrimaryWeapon = nullptr;

	UPROPERTY()
	AGun* SecondaryWeapon = nullptr;

	UPROPERTY()
	AGun* CurrentWeapon = nullptr;

	UPROPERTY()
	int32 CurrentWeaponSlot = 0;
	
};

