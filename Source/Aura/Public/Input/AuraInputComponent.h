// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AuraInputConfig.h"
#include "EnhancedInputComponent.h"
#include "AuraInputComponent.generated.h"

/**
 * 
 */
UCLASS()
class AURA_API UAuraInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()
public:
	
	template<class UserObject,typename PressedFuncType,typename ReleasedFuncType,typename HeldFuncType>
	void BindAbilityActions(UAuraInputConfig* InputConfig,UserObject* Object,PressedFuncType PressedFunc, ReleasedFuncType ReleasedFunc, HeldFuncType HeldFunc);
};

template <class UserObject, typename PressedFuncType, typename ReleasedFuncType, typename HeldFuncType>
void UAuraInputComponent::BindAbilityActions(UAuraInputConfig* InputConfig, UserObject* Object,
	PressedFuncType PressedFunc, ReleasedFuncType ReleasedFunc, HeldFuncType HeldFunc)
{
	check(InputConfig);
	
	for (FAuraInputData InputAction : InputConfig->InputActions)
	{
		if (PressedFunc)
		{
			BindAction(InputAction.InputAction,ETriggerEvent::Started,Object,PressedFunc,InputAction.InputTag);
		}
		if (ReleasedFunc)
		{
			BindAction(InputAction.InputAction,ETriggerEvent::Completed,Object,ReleasedFunc,InputAction.InputTag);
		}
		if (HeldFunc)
		{
			BindAction(InputAction.InputAction,ETriggerEvent::Triggered,Object,HeldFunc,InputAction.InputTag);
		}
	}
}
