 // Fill out your copyright notice in the Description page of Project Settings.


#include "ShooterHUD.h"
#include "Components/TextBlock.h"
#include "Gun.h"
#include "EndCppCharacter.h"
#include "Kismet/GameplayStatics.h"

 
 void UShooterHUD::SetHealthBar(float NewPercent)
 {
 	if (HealthBar&& NewPercent >=0.0f&&NewPercent<=1.0f)
 	{
 		HealthBar->SetPercent(NewPercent);
 	}
 }

 void UShooterHUD::SetZhunxing(bool IsShow)
 {
 	if (ZX)
 	{
 		ZX->SetVisibility(IsShow ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);
 	}
 }
void UShooterHUD::OnWeaponAmmoChanged(int32 NewCurrentAmmo, int32 NewReserAmmo)
 {
 	SetCurrentAmmo(NewCurrentAmmo);
 	SetCurrentReserveAmmo(NewReserAmmo);
 }

 void UShooterHUD::bindgun()
 {
 	AEndCppCharacter * MyCharacter = Cast<AEndCppCharacter>
  (UGameplayStatics::GetPlayerCharacter(this, 0));
 	if (MyCharacter)
 	{
 		if (BoundWeapon)
 		{
 			BoundWeapon->OnAmmoChanged.RemoveDynamic(this, &UShooterHUD::OnWeaponAmmoChanged);
 			BoundWeapon = nullptr;
 		}
 		if (MyCharacter->CurrentWeapon)
 		{
 			BoundWeapon = MyCharacter->CurrentWeapon;
 			BoundWeapon->OnAmmoChanged.AddUniqueDynamic(this, &UShooterHUD::OnWeaponAmmoChanged);
 			OnWeaponAmmoChanged(BoundWeapon->CurrentAmmo, BoundWeapon->CurrentReserveAmmo);
 		}
 	} 	
 }

 void UShooterHUD::ShowHitMarker(bool bHeadShot)
 {
 	if (HitMarker)
 	{
 		HitMarker->SetVisibility(ESlateVisibility::HitTestInvisible);
 		HitMarker->SetRenderOpacity(1.0f);
 		HitMarker->SetColorAndOpacity(bHeadShot ? FLinearColor
 			(1.f, 0.15f, 0.05f, 1.f): FLinearColor::White);
 	} 
 	PlayHitMarkerAnim();
 }

 void UShooterHUD::SetCurrentAmmo(int CurAmo)
 {
 	if (CurrentAmmo)
 	{
 		CurrentAmmo->SetText(FText::AsNumber(CurAmo));
 	}
 }
 void UShooterHUD::SetCurrentReserveAmmo(int CurResAmo)
 {
 	if (CurrentReserveAmmo)
 	{
 		CurrentReserveAmmo->SetText(FText::AsNumber(CurResAmo));
 	}
 }


 
