// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AbilityTask/TargetDataUnderMouse.h"
#include "AbilitySystemComponent.h"

UTargetDataUnderMouse* UTargetDataUnderMouse::CreateTargetDataUnderMouse(UGameplayAbility* OwningAbility)
{
	UTargetDataUnderMouse* MyObj = NewAbilityTask<UTargetDataUnderMouse>(OwningAbility);
	return MyObj;
}

void UTargetDataUnderMouse::Activate()
{
	if (Ability->GetActorInfo().IsLocallyControlled())
	{
		SendCursorTargetData();
	}
	else
	{
		FGameplayAbilitySpecHandle SpecHandle = GetAbilitySpecHandle();
		FPredictionKey PredictionKey = GetActivationPredictionKey();
		AbilitySystemComponent.Get()->AbilityTargetDataSetDelegate(SpecHandle,PredictionKey).AddUObject(this,&UTargetDataUnderMouse::CallTargetDataDelegate);
		const bool bCallDelegate = AbilitySystemComponent.Get()->CallReplicatedTargetDataDelegatesIfSet(SpecHandle,PredictionKey);
		if (!bCallDelegate)
		{
			SetWaitingOnRemotePlayerData();
		}
		
	}

}

void UTargetDataUnderMouse::SendCursorTargetData()
{
	FScopedPredictionWindow ScopedPredictionWindow(AbilitySystemComponent.Get());
	FHitResult HitResult;
	Ability->GetActorInfo().PlayerController.Get()->GetHitResultUnderCursor(ECC_Visibility,false, HitResult);
	FGameplayAbilityTargetData_SingleTargetHit* HitData = new FGameplayAbilityTargetData_SingleTargetHit();
	HitData->HitResult = HitResult;
	
	FGameplayAbilityTargetDataHandle TargetDataHandle;
	TargetDataHandle.Add(HitData);
	AbilitySystemComponent->ServerSetReplicatedTargetData(
	GetAbilitySpecHandle(),GetActivationPredictionKey(),
	TargetDataHandle,FGameplayTag(),AbilitySystemComponent->ScopedPredictionKey);
	
	if (ShouldBroadcastAbilityTaskDelegates())
	{ValidData.Broadcast(TargetDataHandle);}
}

void UTargetDataUnderMouse::CallTargetDataDelegate(const FGameplayAbilityTargetDataHandle& TargetData, FGameplayTag Tag)
{
	AbilitySystemComponent.Get()->ConsumeClientReplicatedTargetData(GetAbilitySpecHandle(),GetActivationPredictionKey());
	if (ShouldBroadcastAbilityTaskDelegates())
	{
		ValidData.Broadcast(TargetData);
	}
}
