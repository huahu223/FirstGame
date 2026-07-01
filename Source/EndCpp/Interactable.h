#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Interactable.generated.h"

class AEndCppCharacter;

UINTERFACE(Blueprintable)
class ENDCPP_API UInteractable : public UInterface
{
	GENERATED_BODY()
};

class ENDCPP_API IInteractable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interact")
	void Interact(AEndCppCharacter* Interactor);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interact")
	void Focus();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interact")
	void Unfocus();
};