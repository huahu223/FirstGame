// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BulletCasing.h" 
#include "NiagaraFunctionLibrary.h"
#include "Sound/SoundBase.h"
#include "NiagaraComponent.h"
#include "Components/AudioComponent.h"
#include "Interactable.h"
#include "Animation/AnimInstance.h"
#include "Components/WidgetComponent.h"
#include "Gun.generated.h"
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams
(FOnAmmoChangedSignature, int32, NewCurrentAmmo, int32, NewReserveAmmo);
UCLASS()
class ENDCPP_API AGun : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGun();
	virtual void Interact_Implementation(AEndCppCharacter* Interactor) override;
	
	virtual void Focus_Implementation() override;
	
	virtual void Unfocus_Implementation() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon|Interact")
	UWidgetComponent* InteractWidget;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(BlueprintReadWrite)
	class AEndCppCharacter * OwnerCharacter;
	
	UPROPERTY(VisibleAnywhere)
	USceneComponent * SceneRoot;
	
	UPROPERTY(VisibleAnywhere)
	USkeletalMeshComponent *SkeletalMesh;
	
	UPROPERTY(EditAnywhere)
	float MaxRange = 2000.0f;
	
	UPROPERTY(EditAnywhere)
	UNiagaraComponent * Fire;
	
	UPROPERTY(EditAnywhere)
	float BulletDamage = 25.0f;
	
	void PullTrigger();
	
	UPROPERTY()
	AController* Controller;
	
	UPROPERTY(EditAnywhere,  BlueprintReadWrite, Category = "Weapon")
	USoundBase * FireSound;
	UPROPERTY(EditAnywhere,  BlueprintReadWrite, Category = "Weapon")
	USoundBase * ReloadSound;
public:
	// 初始/基础散布半径
	UPROPERTY(EditAnywhere,  BlueprintReadWrite, Category = "Weapon")
	float BaseSpreadRange = 10.0f;
	// 每开一枪，散布半径增加多少厘米
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float SpreadIncrement = 25.0f;
	// 散布的最大上限半径
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float MaxSpreadRange = 200.0f;
	//每秒钟散布收回、恢复到精准状态的速度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float SpreadRecoveryRate = 100.0f;
private:
	// 真正参与每一枪计算的动态实时散布值
	float CurrentDynamicSpread = 0.0f;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Ammo")
	int32 MaxAmmo = 30;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Ammo")
	int32 MaxReserveAmmo = 180;
	
	void RefillReserveAmmo();
public:
	UPROPERTY(BlueprintReadOnly, Category = "Weapon|Ammo")
	int32 CurrentAmmo;
	//当前剩余的备弹量
	UPROPERTY(BlueprintReadOnly, Category = "Weapon|Ammo")
	int32 CurrentReserveAmmo;
	//暴露给蓝图的 UI 监听事件
	UPROPERTY(BlueprintAssignable, Category = "Weapon|UI")
	FOnAmmoChangedSignature OnAmmoChanged;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Ammo")
	float ReloadTime = 1.92f;

public:
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void Reload();
	bool CanFire() const { return CurrentAmmo > 0; }
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Stats")
	float FireRate = 0.15f;
	
public:
	// 手臂的腰射开火动画
	UPROPERTY(EditAnywhere, Category = "Weapon|Animation")
	UAnimMontage* CharacterHipFireMontage;
	// 手臂的开镜开火动画
	UPROPERTY(EditAnywhere, Category = "Weapon|Animation")
	UAnimMontage* CharacterADSFireMontage;
	UPROPERTY(EditAnywhere, Category = "Weapon|Animation")
	UAnimMontage* GunHipFireMontage;
	UPROPERTY(EditAnywhere, Category = "Weapon|Animation")
	UAnimMontage* GunADSFireMontage;
	UPROPERTY(EditAnywhere, Category = "Weapon|Animation")
	UAnimMontage* WeaponReloadMontage;
	UPROPERTY(EditAnywhere, Category = "Weapon|Animation")
	class UAnimMontage* CharacterReloadMontage;
	FTimerHandle ReloadTimerHandle;
	
public:
	void PlayGunFireAnimation(bool bIsAiming);
	void CompleteReload();
	bool IsReload = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Fire")
	bool CanFullAuto = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Fire")
	bool FullAuto = true;
	
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	int32 WeaponSlot = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon|Animation")
	TSubclassOf<UAnimInstance> CharacterAnimClass;

protected:
	UPROPERTY(EditAnywhere, Category = "Weapon")
	TSubclassOf<ABulletCasing> CasingClass;
	
public:
	// 视角晃动
	UPROPERTY(EditAnywhere, Category = "Weapon|Recoil")
	float MinRecoilPitch = -1.0f;
	UPROPERTY(EditAnywhere, Category = "Weapon|Recoil")
	float MaxRecoilPitch = -0.5f;
	UPROPERTY(EditAnywhere, Category = "Weapon|Recoil")
	float MaxRecoilYaw = 0.3f;
	UPROPERTY(EditAnywhere, Category = "Weapon|Recoil")
	TSubclassOf<class UCameraShakeBase> WeaponCameraShake;
	
public:
	//击中音效
	UPROPERTY(EditAnywhere, Category = "Weapon|Effects")
	TMap<class UPhysicalMaterial*, class USoundBase*> ImpactSoundMap;
	UPROPERTY(EditAnywhere, Category = "Weapon|Effects")
	USoundBase* HeadShotImpactSound;
	UPROPERTY(EditAnywhere)
	USoundBase * KillSound;
	UPROPERTY(EditAnywhere)
	USoundBase * HeadShotKillSound;
	UPROPERTY(EditAnywhere)
	USoundBase * FireModeSound;
	//无材质声音
	UPROPERTY(EditAnywhere, Category = "Weapon|Effects")
	class USoundBase* DefaultImpactSound;
	//击中特效
	UPROPERTY(EditAnywhere, Category = "Weapon|Effects")
	TMap<class UPhysicalMaterial*, class UNiagaraSystem * > ImpactNiagaraMap;
	//无材质特效
	UPROPERTY(EditAnywhere, Category = "Weapon|Effects")
	class UNiagaraSystem * DefaultImpactNiagara;
	//记录换弹声音
	UPROPERTY()
	class UAudioComponent* ReloadSoundComponent;
	//弹孔
	UPROPERTY(EditAnywhere, Category = "Weapon|Effects")
	TMap<class UPhysicalMaterial*, class UMaterialInterface*> ImpactDecalMap;
	UPROPERTY(EditAnywhere, Category = "Weapon|Effects")
	class UMaterialInterface* DefaultImpactDecal;
	UPROPERTY(EditAnywhere, Category = "Weapon|Effects")
	FVector DecalSize = FVector(10.f, 10.f, 10.f);
	
};
