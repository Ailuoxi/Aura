// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AuraAbilitySystemLibrary.h"

#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "AbilitySystem/Data/CharacterClassInfo.h"
#include "Game/AuraGameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Player/AuraPlayerController.h"
#include "Player/AuraPlayerState.h"
#include "UI/HUD/AuraHUD.h"
#include "UI/WidgetController/AuraWidgetController.h"

UOverlayWidgetController* UAuraAbilitySystemLibrary::GetOverlayWidgetController(const UObject* WorldContextObject)
{
	if(AAuraPlayerController* PC = Cast<AAuraPlayerController>(UGameplayStatics::GetPlayerController(WorldContextObject,0)))
	{
		if (AAuraHUD* HUD = Cast<AAuraHUD>(PC->GetHUD()))
		{
			AAuraPlayerState* PS = PC->GetPlayerState<AAuraPlayerState>();
			UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent();
			UAttributeSet* AS = PS->GetAttributeSet();
			FWidgetControllerParams Params(PC,PS,ASC,AS);
			return HUD->GetOverlayWidgetController(Params);
		}
	}
	return nullptr;
}

UAttributeMenuWidgetController* UAuraAbilitySystemLibrary::GetAttributeMenuWidgetController(
	const UObject* WorldContextObject)
{
	if(AAuraPlayerController* PC = Cast<AAuraPlayerController>(UGameplayStatics::GetPlayerController(WorldContextObject,0)))
	{
		if (AAuraHUD* HUD = Cast<AAuraHUD>(PC->GetHUD()))
		{
			AAuraPlayerState* PS = PC->GetPlayerState<AAuraPlayerState>();
			UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent();
			UAttributeSet* AS = PS->GetAttributeSet();
			FWidgetControllerParams Params(PC,PS,ASC,AS);
			return HUD->GetAttributeMenuWidgetController(Params);
		}
	}
	return nullptr;
}

void UAuraAbilitySystemLibrary::InitializeDefaultAttributes(const UObject* WorldContextObject,
	ECharacterClass CharacterClass, float Level, UAbilitySystemComponent* ASC)
{
	AAuraGameModeBase* AuraGameMode = Cast<AAuraGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (AuraGameMode==nullptr) return ;
	UCharacterClassInfo* ClassInfo = AuraGameMode->CharacterClassInfo;
	AActor* Actor = ASC->GetAvatarActor();
	
	FGameplayEffectContextHandle PrimaryAttributeContect=ASC->MakeEffectContext();
	PrimaryAttributeContect.AddSourceObject(Actor);
	const FGameplayEffectSpecHandle PrimaryAttributeSpec=ASC->MakeOutgoingSpec(ClassInfo->GetClassDefaultInfo(CharacterClass).PrimaryAttributes,Level,PrimaryAttributeContect);
	ASC->ApplyGameplayEffectSpecToSelf(*PrimaryAttributeSpec.Data.Get());
	
	FGameplayEffectContextHandle SecondaryAttributeContect=ASC->MakeEffectContext();
	SecondaryAttributeContect.AddSourceObject(Actor);
	const FGameplayEffectSpecHandle SecondaryAttributeSpec=ASC->MakeOutgoingSpec(ClassInfo->SecondaryAttributes,Level,SecondaryAttributeContect);
	ASC->ApplyGameplayEffectSpecToSelf(*SecondaryAttributeSpec.Data.Get());
	
	FGameplayEffectContextHandle VitalAttributeContect=ASC->MakeEffectContext();
	VitalAttributeContect.AddSourceObject(Actor);
	const FGameplayEffectSpecHandle VitalAttributeSpec=ASC->MakeOutgoingSpec(ClassInfo->VitalAttributes,Level,VitalAttributeContect);
	ASC->ApplyGameplayEffectSpecToSelf(*VitalAttributeSpec.Data.Get());
	
}

void UAuraAbilitySystemLibrary::InitializeDefaultAbilities(const UObject* WorldContextObject,
	UAbilitySystemComponent* ASC)
{
	AAuraGameModeBase* AuraGameMode=Cast<AAuraGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
    if (AuraGameMode==nullptr) return;
	for (TSubclassOf<UGameplayAbility> AbilityClass : AuraGameMode->CharacterClassInfo->CommonAbilities)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass,1);
		ASC->GiveAbility(AbilitySpec);
	}
	
}

UCharacterClassInfo* UAuraAbilitySystemLibrary::GetCharacterClassInfo(const UObject* WorldContextObject)
{
	AAuraGameModeBase* AuraGameMode=Cast<AAuraGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (AuraGameMode==nullptr) return nullptr;
	
	return AuraGameMode->CharacterClassInfo;
	
}
