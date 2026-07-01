#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "WeaponTypes.generated.h"

UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	Mcx UMETA(DisplayName = "MCX"),
	Ar10 UMETA(DisplayName = "AR-10")
};

UCLASS()
class ENDCPP_API UWeaponTypes : public UObject
{
	GENERATED_BODY()
};