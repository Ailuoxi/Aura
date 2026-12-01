// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Data/CharacterClassInfo.h"
#include "Character/AuraCharacterBase.h"
#include "Interaction/EnemyInterface.h"
#include "UI/WidgetController/OverlayWidgetController.h"
#include "AuraEnemy.generated.h"

enum class ECharacterClass : uint8;
class UWidgetComponent;
/**
 * 
 */
UCLASS()
class AURA_API AAuraEnemy : public AAuraCharacterBase,public IEnemyInterface
{
	GENERATED_BODY()
public:
	AAuraEnemy();
	/* 敌人接口 */
	virtual void HighlightEnemy() override;//高亮
	virtual void UnHighlightEnemy() override;//取消高亮
    /*敌人接口结束*/
	
	/*ICombat Interface*/
	virtual int32 GetCharacterLevel() override;
	virtual void Die() override;
	
	
	
	//是否高亮
	UPROPERTY(EditDefaultsOnly,BlueprintReadWrite)
	bool bHighlight = false;
	
    //委托
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChangedSignature OnHealthChanged;
	
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChangedSignature OnMaxHealthChanged;
	
	void HitReactTagChanged(FGameplayTag HitTag,int NewCount);

	UPROPERTY(BlueprintReadOnly,Category="Combat")
	bool bHitReacting = false;

	UPROPERTY(BlueprintReadOnly)
	float WalkSpeed = 250.f;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	float LifeSpan = 5;
	
protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UWidgetComponent>  HealthProgress;
	
	virtual void BeginPlay() override;
	
	virtual void InitAbilityActorInfo() override;
	
	virtual void InitializeAttributes() const override;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Character Level Default")
	int32 Level=1;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Character Level Default")
	ECharacterClass CharacterClass = ECharacterClass::Warrior;
	
};
