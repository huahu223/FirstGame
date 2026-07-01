// Fill out your copyright notice in the Description page of Project Settings.


#include "BulletCasing.h"

// Sets default values
ABulletCasing::ABulletCasing()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
    SetRootComponent(Mesh);
}

// Called when the game starts or when spawned
void ABulletCasing::BeginPlay()
{
	Super::BeginPlay();
	if (Mesh)
	{
		Mesh->SetNotifyRigidBodyCollision(true); 
		Mesh->OnComponentHit.AddDynamic(this, &ABulletCasing::OnHit);
	}
}
// Called every frame
void ABulletCasing::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABulletCasing::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	FVector NormalImpulse, const FHitResult& Hit)
{
	if (HitSound && OtherActor != this)
	{
		//弹壳声音
		UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetActorLocation(),0.5f);
		//立刻把绑定解开
		Mesh->OnComponentHit.RemoveDynamic(this, &ABulletCasing::OnHit);
	}
}

