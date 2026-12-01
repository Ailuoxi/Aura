// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Ability/AuraProjectileSpell.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AuraGameplayTags.h"
#include "Actor/AuraProjectile.h"
#include "Interaction/CombatInterface.h"

void UAuraProjectileSpell::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                           const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                           const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
}

void UAuraProjectileSpell::SpawnProjectile(const FVector& TargetLocation)
{
	
	bool IsServer = GetAvatarActorFromActorInfo()->HasAuthority();
	if (!IsServer) return;//目的是只让服务器端生成
	
	ICombatInterface* CombatInterface= Cast<ICombatInterface>(GetAvatarActorFromActorInfo());
	if (CombatInterface)
	{
		const FVector SpawnLocation = CombatInterface->GetCombatSocketLoction();
		FTransform SpawnTransform;
		FRotator SpawnRotation = (TargetLocation-SpawnLocation).Rotation();
		SpawnRotation.Pitch=0.f;
		SpawnTransform.SetLocation(SpawnLocation);
		SpawnTransform.SetRotation(SpawnRotation.Quaternion());
		
		AAuraProjectile* Projectile = GetWorld()->SpawnActorDeferred<AAuraProjectile>(
		ProjectileClass,SpawnTransform,GetAvatarActorFromActorInfo(),
		Cast<APawn>(GetAvatarActorFromActorInfo()),ESpawnActorCollisionHandlingMethod::AlwaysSpawn);//此函数在生成时会同时初始化
		
		const UAbilitySystemComponent* SourceASC=UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetAvatarActorFromActorInfo());
		const FGameplayEffectSpecHandle DamageSpecHandle=SourceASC->MakeOutgoingSpec(DamageEffectClass,GetAbilityLevel(),SourceASC->MakeEffectContext());
		FAuraGameplayTags GameplayTags = FAuraGameplayTags::Get();
		float ScaledDamage = Damage.GetValueAtLevel(10.f);//用技能等级获取曲线对应的伤害值
		
		UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(DamageSpecHandle,GameplayTags.Damage,ScaledDamage);//调用者设置订阅标签
		Projectile->DamageEffectSpecHandle = DamageSpecHandle;
		Projectile->SetLifeSpan(25.f);
		
		Projectile->FinishSpawning(SpawnTransform);//完成生成，在生成与完成之间，可以进行如赋值，更改设置的操作，或者说赋予其该有的游戏效果规格 
	}
	
}
