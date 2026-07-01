// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Components/Image.h"
#include "Animation/WidgetAnimation.h"
#include "ShooterHUD.generated.h"

class AGun;

UCLASS()
class ENDCPP_API UShooterHUD : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere,meta = (BindWidgetOptional))
	UProgressBar* HealthBar;
	
	void SetHealthBar(float NewPercent);
	
	UPROPERTY(EditAnywhere,meta = (BindWidgetOptional))
	UImage* ZX;
	void SetZhunxing(bool IsShow);
	
	UPROPERTY(EditAnywhere,meta = (BindWidgetOptional))
	UTextBlock* CurrentAmmo;
	void SetCurrentAmmo(int CurAmo);
	
	UPROPERTY(EditAnywhere,meta = (BindWidgetOptional))
	UTextBlock* CurrentReserveAmmo;
	void SetCurrentReserveAmmo(int CurResAmo);
	
	public:
	UFUNCTION()
	void OnWeaponAmmoChanged(int32 NewCurrentAmmo,int32 NewReserAmmo);
	void bindgun();

	UPROPERTY()
	class AGun* BoundWeapon = nullptr;
	//击中图标反馈
public:
	UPROPERTY(EditAnywhere, meta = (BindWidgetOptional))
	UImage* HitMarker;
	
	UFUNCTION(BlueprintImplementableEvent)
	void PlayHitMarkerAnim();
	
	UFUNCTION(BlueprintCallable)
	void ShowHitMarker(bool bHeadShot);
};
