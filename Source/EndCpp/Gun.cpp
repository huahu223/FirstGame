// Fill out your copyright notice in the Description page of Project Settings.


#include "Gun.h"
#include "BulletCasing.h"
#include "EndCppCharacter.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "AICharacter.h"
#include "Components/WidgetComponent.h"
#include "Kismet/GamePlayStatics.h"

#define LOG(X) UE_LOG(LogTemp,Display,TEXT(X))
// Sets default values
AGun::AGun()	
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	SceneRoot = CreateDefaultSubobject<USceneComponent>("SceneComponent");
	SetRootComponent(SceneRoot);
	
	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>("SkeletalMesh");
	SkeletalMesh->SetupAttachment(SceneRoot);
	
	Fire = CreateDefaultSubobject<UNiagaraComponent>("Fire");
	Fire->SetupAttachment(SkeletalMesh);
//Widget
	InteractWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("InteractWidget"));
	InteractWidget->SetupAttachment(SceneRoot);
	InteractWidget->SetWidgetSpace(EWidgetSpace::Screen);
	InteractWidget->SetDrawSize(FVector2D(160.0f, 40.0f));
	InteractWidget->SetRelativeLocation(FVector(0.0f, 0.0f, 40.0f));
	InteractWidget->SetHiddenInGame(true);
}

void AGun::Interact_Implementation(AEndCppCharacter* Interactor)
{
	IInteractable::Interact_Implementation(Interactor);
	if (!Interactor)
	{
		return;
	}
	Interactor->PickUpWeapon(this);
}

void AGun::Focus_Implementation()
{
	IInteractable::Focus_Implementation();
	if (InteractWidget)
	{
		InteractWidget->SetHiddenInGame(false);
	}
}

void AGun::Unfocus_Implementation()
{
	IInteractable::Unfocus_Implementation();
	if (InteractWidget)
	{
		InteractWidget->SetHiddenInGame(true);
	}
}

// Called when the game starts or when spawned
void AGun::BeginPlay()
{
	Super::BeginPlay();
	Fire->Deactivate();
	CurrentDynamicSpread = BaseSpreadRange;
	CurrentAmmo = MaxAmmo;
	CurrentReserveAmmo = MaxReserveAmmo;
	OnAmmoChanged.Broadcast(CurrentAmmo, CurrentReserveAmmo);
}

// Called every frame
void AGun::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (CurrentDynamicSpread > BaseSpreadRange)
	{
		CurrentDynamicSpread -= SpreadRecoveryRate * DeltaTime;
		if (CurrentDynamicSpread < BaseSpreadRange)
		{
			CurrentDynamicSpread = BaseSpreadRange;
		}
	}
}

void AGun::PullTrigger()
{
	if (!CanFire())
	{
		UE_LOG(LogTemp,Display,TEXT("No bullet"));
		return; 
	}
	if (IsReload)
	{
		UAnimInstance* WeaponAnimInstance = SkeletalMesh->GetAnimInstance();
		if (WeaponAnimInstance && WeaponReloadMontage)
		{
			WeaponAnimInstance->Montage_Stop(0.1f, WeaponReloadMontage);
		}
		AEndCppCharacter* MyCharacter = Cast<AEndCppCharacter>(GetOwner());
		if (MyCharacter)
		{
			UAnimInstance* CharAnimInstance = MyCharacter->GetMesh()->GetAnimInstance();
			if (CharAnimInstance && CharacterReloadMontage)
			{
				CharAnimInstance->Montage_Stop(0.1f, CharacterReloadMontage);
			}
		}
		if (ReloadSoundComponent && ReloadSoundComponent->IsPlaying())
		{
			ReloadSoundComponent->Stop();
		}
		GetWorldTimerManager().ClearTimer(ReloadTimerHandle);
		IsReload = false;
	}
	CurrentAmmo--;
	//广播
	OnAmmoChanged.Broadcast(CurrentAmmo, CurrentReserveAmmo);
	Fire->Activate(true);
	UGameplayStatics::PlaySoundAtLocation(this,FireSound,GetActorLocation());
	if (CasingClass && SkeletalMesh)
	{
		//在插槽的位置和朝向生成弹壳
		FTransform SocketTransform = SkeletalMesh->GetSocketTransform("Casing");
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = GetInstigator();
		GetWorld()->SpawnActor<ABulletCasing>(CasingClass, SocketTransform.GetLocation(),
			SocketTransform.GetRotation().Rotator(), SpawnParams);
	}
	if (Controller)
	{
		FVector ViewPointLocation;
		FRotator ViewRotation;
		Controller->GetPlayerViewPoint(ViewPointLocation, ViewRotation);
		//DrawDebugCamera(GetWorld(),ViewPointLocation, ViewRotation,90.0f,2.0f,FColor::Green,true);
		
		FVector EndLocation = ViewPointLocation + ViewRotation.Vector() * MaxRange;
		FVector RandomOffset = FVector(
		  FMath::FRandRange(-CurrentDynamicSpread, CurrentDynamicSpread),
		  FMath::FRandRange(-CurrentDynamicSpread, CurrentDynamicSpread),
		  FMath::FRandRange(-CurrentDynamicSpread, CurrentDynamicSpread));
		EndLocation = EndLocation + RandomOffset;
		CurrentDynamicSpread += SpreadIncrement;
		if (CurrentDynamicSpread > MaxSpreadRange)
		{
			CurrentDynamicSpread = MaxSpreadRange; 
		}
		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		Params.AddIgnoredActor(GetOwner());
		Params.bReturnPhysicalMaterial = true;
		bool IsHit = GetWorld()->LineTraceSingleByChannel(Hit,ViewPointLocation,EndLocation,ECC_GameTraceChannel2 ,
			Params);
		/*FColor LineColor = IsHit ? FColor::Green : FColor::Red; 
		DrawDebugLine(GetWorld(),ViewPointLocation,EndLocation,LineColor, false,2.0f,0,1.5f);*/
		if (IsHit)
		{
			//DrawDebugSphere(GetWorld(), Hit.ImpactPoint,5.0f,12,FColor::Green,true);
			AActor *HitActor = Hit.GetActor();
			bool bHeadShot = false;
			if (HitActor)
			{
				float FinalDamage = BulletDamage;
				FName HitBone = Hit.BoneName;
				UE_LOG(LogTemp,Display,TEXT("Bone :%s"),*Hit.BoneName.ToString());
				if (HitBone == TEXT("neck_02")) 
				{
					bHeadShot = true;
					FinalDamage *= 2.0f;
				}
				else if (HitBone.ToString().Contains(TEXT("arm")) || 
					HitBone.ToString().Contains(TEXT("thigh"))
					|| HitBone.ToString().Contains(TEXT("foot"))||
					HitBone.ToString().Contains(TEXT("calf"))||
					HitBone.ToString().Contains(TEXT("weapon")))
				{
					FinalDamage *= 0.5f;
				}
					UGameplayStatics::ApplyDamage(HitActor,FinalDamage,Controller,this,
						UDamageType::StaticClass());
				AAICharacter* HitEnemy = Cast<AAICharacter>(HitActor);
				if (HitEnemy && !HitEnemy->IsAlive)
				{
					USoundBase* SoundToPlay = bHeadShot ? HeadShotKillSound : KillSound;
					UGameplayStatics::PlaySoundAtLocation(this,
						SoundToPlay, GetActorLocation());
				}

					AEndCppCharacter* OwnerChar = Cast<AEndCppCharacter>(GetOwner());
				    AAICharacter* HitAI = Cast<AAICharacter>(HitActor);
					if (OwnerChar&&HitEnemy)
					{
						OwnerChar->ShowHitMarker(bHeadShot);
					}
			}
			//击中音效
			USoundBase* SoundToPlay = DefaultImpactSound;
			UPhysicalMaterial* HitPhysMat = Hit.PhysMaterial.Get();
			if (HitPhysMat)
			{
				if (USoundBase * *FoundSound = ImpactSoundMap.Find(HitPhysMat))
				{
					SoundToPlay = *FoundSound;
				}
			}
			USoundBase* FinalImpactSound = bHeadShot && HeadShotImpactSound? HeadShotImpactSound: SoundToPlay;
			if (FinalImpactSound)
			{
				UGameplayStatics::PlaySoundAtLocation(this, FinalImpactSound, Hit.ImpactPoint);
			}
			//击中特效
			UNiagaraSystem * NiagaraToPlay = DefaultImpactNiagara;
			if (HitPhysMat)
			{
				if (UNiagaraSystem * *Niagara = ImpactNiagaraMap.Find(HitPhysMat))
				{
					NiagaraToPlay = *Niagara;
				}
			}
			if (NiagaraToPlay)
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(),NiagaraToPlay,
				Hit.ImpactPoint,Hit.ImpactNormal.Rotation());
			}
			//弹孔
			UMaterialInterface* DecalToPlay = DefaultImpactDecal;
			if (HitPhysMat)
			{
				if (UMaterialInterface** FoundDecal = ImpactDecalMap.Find(HitPhysMat))
				{
					DecalToPlay = *FoundDecal;
				}
			}
			if (DecalToPlay)
			{
				UGameplayStatics::SpawnDecalAtLocation(GetWorld(),DecalToPlay,DecalSize,
					Hit.ImpactPoint,(-Hit.ImpactNormal).Rotation(),20.0f);
			}
		}
	}
}
void AGun::CompleteReload()
{
	int32 AmmoNeeded = MaxAmmo - CurrentAmmo;
	int32 AmmoToTake = FMath::Min(AmmoNeeded, CurrentReserveAmmo);
	CurrentAmmo += AmmoToTake;
	CurrentReserveAmmo -= AmmoToTake;
	IsReload = false;
	OnAmmoChanged.Broadcast(CurrentAmmo, CurrentReserveAmmo);
}

void AGun::RefillReserveAmmo()
{
	CurrentReserveAmmo = MaxReserveAmmo;
	OnAmmoChanged.Broadcast(CurrentAmmo, CurrentReserveAmmo);
}

//换弹
void AGun::Reload()
{
	if (CurrentAmmo >= MaxAmmo || CurrentReserveAmmo <= 0||IsReload)
	{
		return;
	}
	//换弹音效
	if (ReloadSound)
	{
		ReloadSoundComponent = UGameplayStatics::SpawnSound2D(this, ReloadSound);
	}
	//播放枪械换弹
	UAnimInstance* WeaponAnimInstance = SkeletalMesh->GetAnimInstance();
	if (WeaponAnimInstance && WeaponReloadMontage)
	{
		WeaponAnimInstance->Montage_Play(WeaponReloadMontage);
	}
	//播放角色换弹
	AEndCppCharacter* MyCharacter = Cast<AEndCppCharacter>(GetOwner());
	if (MyCharacter)
	{
		UAnimInstance* CharAnimInstance = MyCharacter->GetMesh()->GetAnimInstance();
		if (CharAnimInstance && CharacterReloadMontage)
		{
			CharAnimInstance->Montage_Play(CharacterReloadMontage);
		}
	}
	IsReload = true;
	GetWorldTimerManager().SetTimer(ReloadTimerHandle, this,
		&AGun::CompleteReload, ReloadTime, false);
}

void AGun::PlayGunFireAnimation(bool IsAim)
{
	UAnimInstance* AnimInstance = SkeletalMesh->GetAnimInstance();
	UAnimMontage* MontageToPlay = IsAim ? GunADSFireMontage : GunHipFireMontage;
	if (AnimInstance && MontageToPlay)
	{
		AnimInstance->Montage_Play(MontageToPlay);
	}
}


