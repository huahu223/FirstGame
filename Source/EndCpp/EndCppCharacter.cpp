// Copyright Epic Games, Inc. All Rights Reserved.

#include "EndCppCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "EndCpp.h"
#include "EndCppPlayerController.h"
#include "Interactable.h"

AEndCppCharacter::AEndCppCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	
	GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;
	
	/*// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
	*/
}

void AEndCppCharacter::BeginPlay()
{
	Super::BeginPlay();

	Health = MaxHealth;
	OnTakeAnyDamage.AddDynamic(this, &AEndCppCharacter::OnTakeDamage);
	PrimaryWeapon = nullptr;
	SecondaryWeapon = nullptr;
	CurrentWeapon = nullptr;
	if (GunClass)
	{
		PrimaryWeapon = GetWorld()->SpawnActor<AGun>(GunClass);
		if (PrimaryWeapon)
		{
			PrimaryWeapon->SetActorHiddenInGame(true);
			PrimaryWeapon->SetActorEnableCollision(false);
		}
	}
	if (SecondaryGunClass)
	{
		SecondaryWeapon = GetWorld()->SpawnActor<AGun>(SecondaryGunClass);
		if (SecondaryWeapon)
		{
			SecondaryWeapon->SetActorHiddenInGame(true);
			SecondaryWeapon->SetActorEnableCollision(false);
		}
	}
	if (PrimaryWeapon)
	{
		SwitchWeapon(0);
	}
	else if (SecondaryWeapon)
	{
		SwitchWeapon(1);
	}
	AEndCppPlayerController* PlayerController = Cast<AEndCppPlayerController>(GetController());
	if (PlayerController && PlayerController->HUDWidget)
	{
		PlayerController->HUDWidget->bindgun();
	}

	FirstPersonCamera = FindComponentByClass<UCameraComponent>();
	StandMeshZ = GetMesh()->GetRelativeLocation().Z;
}
void AEndCppCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	//蹲
	FVector MeshLocation = GetMesh()->GetRelativeLocation();
	float TargetMeshZ = bIsCrouched ? StandMeshZ - 1.0f : StandMeshZ;
	MeshLocation.Z = FMath::FInterpTo(MeshLocation.Z, TargetMeshZ, DeltaTime, 10.f);
	GetMesh()->SetRelativeLocation(MeshLocation);
	
	if (GetController())
	{
		float ControlPitch = GetControlRotation().Pitch;
		FRotator CurrentMeshRot = GetMesh()->GetRelativeRotation();
		GetMesh()->SetRelativeRotation(FRotator(ControlPitch, CurrentMeshRot.Yaw, CurrentMeshRot.Roll));
	}
	if (FirstPersonCamera)
	{
		// 目标 FOV：根据是否在瞄准，决定是要去 75 还是回 105
		float TargetFOV = IsAim ? AimFOV : DefaultFOV;
		float CurrentFOV = FirstPersonCamera->FieldOfView;
		// 如果当前还没到达目标，就进行平滑过渡（插值）
		if (!FMath::IsNearlyEqual(CurrentFOV, TargetFOV))
		{
			float SmoothFOV = FMath::FInterpTo(CurrentFOV, TargetFOV, DeltaTime, 10.0f);
			FirstPersonCamera->SetFieldOfView(SmoothFOV);
		}
	}
	CheckInteractFocus();
}

void AEndCppCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AEndCppCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AEndCppCharacter::DoJumpEnd);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AEndCppCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AEndCppCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AEndCppCharacter::Look);
		//Shoot
		//EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Started, this, &AEndCppCharacter::Shoot);
		//玩家刚按下开火键，触发 StartShoot
		EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Started, this, &AEndCppCharacter::StartShoot);
		//玩家松开开火键，触发 StopShoot
		EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Completed, this, &AEndCppCharacter::StopShoot);
		
		EnhancedInputComponent->BindAction(RunAction, ETriggerEvent::Started, this, &AEndCppCharacter::StartRun);
		EnhancedInputComponent->BindAction(RunAction, ETriggerEvent::Completed, this, &AEndCppCharacter::StopRun);
		
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &AEndCppCharacter::StartAim);
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &AEndCppCharacter::StopAim);
		
		EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Started, this, &AEndCppCharacter::Reload);
		
		EnhancedInputComponent->BindAction(SqautAction, ETriggerEvent::Started, this, &AEndCppCharacter::Sqaut);
		EnhancedInputComponent->BindAction(SqautAction, ETriggerEvent::Completed, this, &AEndCppCharacter::StopSqaut);
		
		EnhancedInputComponent->BindAction(PrimaryWeaponAction, ETriggerEvent::Started, this, &AEndCppCharacter::SwitchToPrimaryWeapon);
		EnhancedInputComponent->BindAction(SecondaryWeaponAction, ETriggerEvent::Started, this, &AEndCppCharacter::SwitchToSecondaryWeapon);
		
		EnhancedInputComponent->BindAction(DropAction, ETriggerEvent::Started, this, &AEndCppCharacter::Drop);
		EnhancedInputComponent->BindAction(PickAction, ETriggerEvent::Started, this, &AEndCppCharacter::Interact);
		
		EnhancedInputComponent->BindAction(ChangeFireModeAction, ETriggerEvent::Started, this, &AEndCppCharacter::FireMode);
	}
	else
	{
		UE_LOG(LogEndCpp, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}



void AEndCppCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void AEndCppCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AEndCppCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void AEndCppCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		float CurrentSensitivity = IsAim ? AimSensitivity : BaseSensitivity;
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw*CurrentSensitivity);
		AddControllerPitchInput(Pitch*CurrentSensitivity);
	}
}

void AEndCppCharacter::DoJumpStart()
{
	IsInAirState = true;
	UpdateMovementState();
	Jump();
}

void AEndCppCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}

void AEndCppCharacter::Reload()
{
    if (!CurrentWeapon) return;
	CurrentWeapon->Reload();
	UpDateHUD();
}

void AEndCppCharacter::Shoot()
{
	if (CurrentWeapon)
	{
		if (!CurrentWeapon->CanFire())
		{
			StopShoot(); 
			return; 
		}
		CurrentWeapon->PullTrigger();
		//UpDateHUD();
		APlayerController* PlayerController = Cast<APlayerController>(GetController());
		if (PlayerController)
		{
			float RecoilPitch = FMath::FRandRange(CurrentWeapon->MinRecoilPitch, CurrentWeapon->MaxRecoilPitch);
			float RecoilYaw = FMath::FRandRange(-CurrentWeapon->MaxRecoilYaw, CurrentWeapon->MaxRecoilYaw);
			PlayerController->AddPitchInput(RecoilPitch);
			PlayerController->AddYawInput(RecoilYaw);
		}
		CurrentWeapon->PlayGunFireAnimation(IsAim);
		//播放人物手臂的蒙太奇
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		if (AnimInstance)
		{
			// 根据 IsAim 决定播放哪一个手臂动画
			UAnimMontage* MontageToPlay = IsAim ? CurrentWeapon->CharacterADSFireMontage : CurrentWeapon->CharacterHipFireMontage;
            
			if (MontageToPlay)
			{
				AnimInstance->Montage_Play(MontageToPlay);
			}
		}
	}
}

void AEndCppCharacter::Sqaut()
{
	bWantsToSquat = true;
	Crouch();
	UpdateMovementState();
}

void AEndCppCharacter::StopSqaut()
{
	bWantsToSquat = false;
	UnCrouch();
	UpdateMovementState();
}

void AEndCppCharacter::UpdateMovementState()
{
	if (bWantsToSquat)
	{
		IsRun = false;
		GetCharacterMovement()->MaxWalkSpeed = 50.f;
		return;
	}
	if (IsInAirState)
	{
		IsRun = false;
		GetCharacterMovement()->MaxWalkSpeed = 400.f;
		return;
	}
	else if (IsAim)
	{
		IsRun = false;
		GetCharacterMovement()->MaxWalkSpeed = 400.f;
		return;
	}
	else if (bWantsToRun)
	{
		IsRun = true;
		GetCharacterMovement()->MaxWalkSpeed = 600.f;
	}
	else
	{
		IsRun = false;
		GetCharacterMovement()->MaxWalkSpeed = 400.f;
	}
}

void AEndCppCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
	IsInAirState = false;
	UpdateMovementState();
	
}


void AEndCppCharacter::StartRun()
{
	bWantsToRun = true;     
	UpdateMovementState();
}

void AEndCppCharacter::StopRun()
{
	bWantsToRun = false;
	UpdateMovementState();
}

void AEndCppCharacter::StartAim()
{
	IsAim = true;
	UpdateMovementState();
	AEndCppPlayerController* PlayerController = Cast<AEndCppPlayerController>(GetController());
	if (PlayerController != nullptr&&PlayerController->HUDWidget)
	{
		PlayerController->HUDWidget->SetZhunxing(false);
	}
}
void AEndCppCharacter::StopAim()
{
	IsAim = false;
	UpdateMovementState();
	AEndCppPlayerController* PlayerController = Cast<AEndCppPlayerController>(GetController());
	if (PlayerController != nullptr&&PlayerController->HUDWidget)
	{
		PlayerController->HUDWidget->SetZhunxing(true);
	}
}

void AEndCppCharacter::SwitchToPrimaryWeapon()
{
	SwitchWeapon(0);
}

void AEndCppCharacter::SwitchToSecondaryWeapon()
{
	SwitchWeapon(1);
}

void AEndCppCharacter::Drop()
{
	DropCurrentWeapon();
}

void AEndCppCharacter::Interact()
{
	/*已切换蓝图接口
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	if (CurrentWeapon)
	{
		Params.AddIgnoredActor(CurrentWeapon);
	}
	FHitResult Hit;
	FVector ViewLocation;
	FRotator ViewRotation ;
	Controller->GetPlayerViewPoint(ViewLocation,ViewRotation);
	FVector EndLocation = ViewLocation+ViewRotation.Vector()*300;
	GetWorld()->LineTraceSingleByChannel(Hit,ViewLocation,
		EndLocation,ECC_Visibility,Params);
	DrawDebugLine(GetWorld(),ViewLocation,EndLocation,FColor::Red,false,2.0f);
	AActor *HitActor = Hit.GetActor();
	if (HitActor)
	{
		UE_LOG(LogTemp,Display,TEXT("Hit Actor: %s"),*HitActor->GetName());	
	}
	AGun * HitGun = Cast<AGun>(HitActor);
	if (HitGun)
	{
		PickUpWeapon(HitGun);
	}*/
	if (!Controller)
	{
		return;
	}
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	if (CurrentWeapon)
	{
		Params.AddIgnoredActor(CurrentWeapon);
	}
	FHitResult Hit;
	FVector ViewLocation;
	FRotator ViewRotation;
	Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);
	FVector EndLocation = ViewLocation + ViewRotation.Vector() * 300.0f;
	bool bHit = GetWorld()->LineTraceSingleByChannel(Hit,
		ViewLocation,EndLocation,ECC_Visibility,Params);
	if (!bHit)
	{
		return;
	}
	AActor* HitActor = Hit.GetActor();
	if (!HitActor)
	{
		return;
	}
	if (HitActor->GetClass()->ImplementsInterface(UInteractable::StaticClass()))
	{
		IInteractable::Execute_Interact(HitActor, this);
	}
}
void AEndCppCharacter::FireMode()
{
	if (!CurrentWeapon) return;
	if (!CurrentWeapon->CanFullAuto)
	{
		CurrentWeapon->FullAuto  = false;
		return;
	}
	CurrentWeapon->FullAuto = !CurrentWeapon->FullAuto;
	if (CurrentWeapon->FireModeSound)
	{
		UGameplayStatics::PlaySound2D(this,CurrentWeapon->FireModeSound);
	}
}

void AEndCppCharacter::CheckInteractFocus()
{
	if (!Controller)
	{
		return;
	}
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	if (CurrentWeapon)
	{
		Params.AddIgnoredActor(CurrentWeapon);
	}
	FVector ViewLocation;
	FRotator ViewRotation;
	Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);
	FVector EndLocation = ViewLocation + ViewRotation.Vector() * 300.0f;
	FHitResult Hit;
	bool bHit = GetWorld()->LineTraceSingleByChannel(Hit,ViewLocation,EndLocation,
		ECC_Visibility,Params);

	AActor* NewFocusActor = nullptr;

	if (bHit && Hit.GetActor() &&
		Hit.GetActor()->GetClass()->ImplementsInterface(UInteractable::StaticClass()))
	{
		NewFocusActor = Hit.GetActor();
	}
	if (NewFocusActor == FocusedInteractActor)
	{
		return;
	}
	if (FocusedInteractActor &&
	FocusedInteractActor->GetClass()->ImplementsInterface(UInteractable::StaticClass()))
	{
		IInteractable::Execute_Unfocus(FocusedInteractActor);
	}

	FocusedInteractActor = NewFocusActor;

	if (FocusedInteractActor &&
		FocusedInteractActor->GetClass()->ImplementsInterface(UInteractable::StaticClass()))
	{
		IInteractable::Execute_Focus(FocusedInteractActor);
	}
}


void AEndCppCharacter::OnTakeDamage(AActor* DamagedActor, float Damage, const class UDamageType* DamageType,
                                    class AController* InstigatedBy, AActor* DamageCauser)
{
	if (IsAlive)
	{
		Health -= Damage;
		UpDateHUD();
		UE_LOG(LogTemp,Display,TEXT("%f"),Damage);
		if (Health <= 0)
		{
		    IsAlive = false;
			Health = 0.0f;
			StopShoot();
			if (PrimaryWeapon)
			{
				PrimaryWeapon->Destroy();
				PrimaryWeapon = nullptr;
			}
			if (SecondaryWeapon)
			{
				SecondaryWeapon->Destroy();
				SecondaryWeapon = nullptr;
			}
			CurrentWeapon = nullptr;
			GetCharacterMovement()->DisableMovement();
			GetCharacterMovement()->StopMovementImmediately();
			GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			if (AController* MyController = GetController())
			{
				DisableInput(Cast<APlayerController>(MyController));
			}
			DetachFromControllerPendingDestroy();
			SetLifeSpan(3.0f);
		}
	}
}

void AEndCppCharacter::UpDateHUD()
{
	AEndCppPlayerController* PlayerController = Cast<AEndCppPlayerController>(GetController());
	if (PlayerController != nullptr&&PlayerController->HUDWidget)
	{
		float NewPercent = (float)Health / MaxHealth;
		if (NewPercent < 0.0f)
		{
			NewPercent = 0.0f;
		}
		PlayerController->HUDWidget->SetHealthBar(NewPercent);
	}
}


void AEndCppCharacter::StartShoot()
{
	if (!IsAlive || !CurrentWeapon||IsRun) return;
	Shoot();
	if(CurrentWeapon->FullAuto)
	{
		GetWorld()->GetTimerManager().SetTimer(FireTimerHandle,
		this, &AEndCppCharacter::Shoot, CurrentWeapon->FireRate, true);
	}
}
void AEndCppCharacter::StopShoot()
{
	GetWorld()->GetTimerManager().ClearTimer(FireTimerHandle);
}

void AEndCppCharacter::ShowHitMarker(bool bHeadShot)
{
	AEndCppPlayerController* PlayerController = Cast<AEndCppPlayerController>(GetController());
	if (PlayerController != nullptr&&PlayerController->HUDWidget)
	{
		PlayerController->HUDWidget->ShowHitMarker(bHeadShot);
	}
	
}

void AEndCppCharacter::PickUpWeapon(AGun* NewWeapon)
{
	if (!NewWeapon) return;
	const int32 NewSlot = NewWeapon->WeaponSlot == 1 ? 1 : 0;
	AGun*& WeaponInSlot = NewSlot == 1 ? SecondaryWeapon : PrimaryWeapon;

	if (WeaponInSlot && WeaponInSlot != NewWeapon)
	{
		AGun* OldWeapon = WeaponInSlot;
		if (OldWeapon == CurrentWeapon)
		{
			StopShoot();
			CurrentWeapon = nullptr;
		}
		OldWeapon->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		OldWeapon->SetOwner(nullptr);
		OldWeapon->OwnerCharacter = nullptr;
		OldWeapon->Controller = nullptr;
		OldWeapon->SetActorHiddenInGame(false);
		OldWeapon->SetActorEnableCollision(true);
		OldWeapon->SetActorRotation(GetActorRotation()+FRotator(0,0,90.0f));
		FVector DropStart = GetActorLocation() + GetActorForwardVector() * 120.0f + FVector(0, 0, 50);
		FVector DropEnd = DropStart - FVector(0, 0, 300);
		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		Params.AddIgnoredActor(OldWeapon);

		if (GetWorld()->LineTraceSingleByChannel(Hit, DropStart, DropEnd, ECC_Visibility, Params))
		{
			OldWeapon->SetActorLocation(Hit.ImpactPoint +FVector(0, 0, 10));
		}
		else
		{
			OldWeapon->SetActorLocation(GetActorLocation() + GetActorForwardVector() * 120.0f);
		}
	}
	WeaponInSlot = NewWeapon;
	SwitchWeapon(NewSlot);
}

void AEndCppCharacter::DropCurrentWeapon()
{
	if (!CurrentWeapon) return;
	StopShoot();
	AGun* DroppedWeapon = CurrentWeapon;
	if (CurrentWeaponSlot == 1) SecondaryWeapon = nullptr;
	else PrimaryWeapon = nullptr;

	CurrentWeapon = nullptr;
	DroppedWeapon->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	DroppedWeapon->SetOwner(nullptr);
	DroppedWeapon->OwnerCharacter = nullptr;
	DroppedWeapon->Controller = nullptr;
	DroppedWeapon->SetActorHiddenInGame(false);
	DroppedWeapon->SetActorEnableCollision(true);
	DroppedWeapon->SetActorRotation(GetActorRotation()+FRotator(0,0,90.0f));
	FVector DropStart = GetActorLocation() + GetActorForwardVector() * 120.0f + FVector(0, 0, 50);
	FVector DropEnd = DropStart - FVector(0, 0, 300);
	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	Params.AddIgnoredActor(DroppedWeapon);

	if (GetWorld()->LineTraceSingleByChannel(Hit, DropStart, DropEnd, ECC_Visibility, Params))
	{
		DroppedWeapon->SetActorLocation(Hit.ImpactPoint +FVector(0, 0, 10));
	}
	else
	{
		DroppedWeapon->SetActorLocation(GetActorLocation() + GetActorForwardVector() * 120.0f);
	}

	if (PrimaryWeapon)
	{
		SwitchWeapon(0);
	}
	else if (SecondaryWeapon)
	{
		SwitchWeapon(1);
	}
}

void AEndCppCharacter::SwitchWeapon(int32 NewWeaponSlot)
{
	AGun* NewWeapon = NewWeaponSlot == 1 ? SecondaryWeapon : PrimaryWeapon;
	if (!NewWeapon || NewWeapon == CurrentWeapon)
	{
		return;
	}

	StopShoot();

	if (CurrentWeapon)
	{
		CurrentWeapon->SetActorHiddenInGame(true);
		CurrentWeapon->SetActorEnableCollision(false);
	}

	CurrentWeapon = NewWeapon;
	CurrentWeaponSlot = NewWeaponSlot == 1 ? 1 : 0;

	CurrentWeapon->SetOwner(this);
	CurrentWeapon->OwnerCharacter = this;
	CurrentWeapon->Controller = GetController();

	CurrentWeapon->AttachToComponent(GetMesh(),
		FAttachmentTransformRules::SnapToTargetIncludingScale,NAME_None);

	if (CurrentWeapon->SkeletalMesh)
	{
		UClass* GunAnimClass = CurrentWeapon->SkeletalMesh->GetAnimClass();
		if (GunAnimClass)
		{
			CurrentWeapon->SkeletalMesh->SetAnimInstanceClass(nullptr);
			CurrentWeapon->SkeletalMesh->SetAnimInstanceClass(GunAnimClass);
		}
	}

	CurrentWeapon->SetActorHiddenInGame(false);
	CurrentWeapon->SetActorEnableCollision(false);

	if (CurrentWeapon->CharacterAnimClass)
	{
		GetMesh()->SetAnimInstanceClass(CurrentWeapon->CharacterAnimClass);
	}

	AEndCppPlayerController* PlayerController = Cast<AEndCppPlayerController>(GetController());
	if (PlayerController && PlayerController->HUDWidget)
	{
		PlayerController->HUDWidget->bindgun();
	}
}
