// Fill out your copyright notice in the Description page of Project Settings.

#include "EndCppCharacter.h"
#include "Gun.h"
#include "AmmoBox.h"

// Sets default values
AAmmoBox::AAmmoBox()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	//Widget
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;
	InteractWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("InteractWidget"));
	InteractWidget->SetupAttachment(RootComponent);
	InteractWidget->SetWidgetSpace(EWidgetSpace::Screen);
	InteractWidget->SetDrawSize(FVector2D(160.0f, 40.0f));
	InteractWidget->SetRelativeLocation(FVector(0.0f, 0.0f, 40.0f));
	InteractWidget->SetHiddenInGame(true);
}

// Called when the game starts or when spawned
void AAmmoBox::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AAmmoBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AAmmoBox::Interact_Implementation(AEndCppCharacter* Interactor)
{
	IInteractable::Interact_Implementation(Interactor);
	if (!Interactor || !Interactor->CurrentWeapon)
	{
		return;
	}
	Interactor->CurrentWeapon->RefillReserveAmmo();
	UGameplayStatics::PlaySound2D(this,AmmoBoxSound);
}

void AAmmoBox::Focus_Implementation()
{
	IInteractable::Focus_Implementation();
	if (InteractWidget)
	{
		InteractWidget->SetHiddenInGame(false);
	}
}

void AAmmoBox::Unfocus_Implementation()
{
	IInteractable::Unfocus_Implementation();
	if (InteractWidget)
	{
		InteractWidget->SetHiddenInGame(true);
	}
}

