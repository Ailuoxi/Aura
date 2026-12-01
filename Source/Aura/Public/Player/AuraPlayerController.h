// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Input/AuraInputConfig.h"
#include "AuraPlayerController.generated.h"

class UDamageWidgetComponent;
class USplineComponent;
class UAuraAbilitySystemComponent;
class IEnemyInterface;
/**
 * 
 */
UCLASS()
class AURA_API AAuraPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	AAuraPlayerController();

	UFUNCTION(Client,Reliable)
	void ShowDamageText(float Damage,ACharacter* TargerCharacter);
	
	
protected :
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	virtual void PlayerTick(float DeltaTime) override;
//输入绑定函数
	void Move(const struct FInputActionValue& Value);
	
	bool bShiftPressed = false;
	void ShiftPressed() {bShiftPressed = true;};
	void ShiftReleased() {bShiftPressed = false;};
	
	
	void PressedFunc(FGameplayTag Tag);
	void ReleasedFunc(FGameplayTag Tag);
	void HeldFunc(FGameplayTag Tag);
	
public:
	//输入映射以及输入行为
	UPROPERTY(EditAnywhere,Category="Input")
	TObjectPtr<class UInputMappingContext> AuraContext;

	UPROPERTY(EditAnywhere,Category="Input")
	TObjectPtr<class UInputAction> MoveAction;
	
	UPROPERTY(EditAnywhere,Category="Input")
	TObjectPtr<class UInputAction> ShiftAction;
	
private:
	//碰撞结果
	FHitResult HitResult;
	//光标追踪函数
	void CursorTrace();
	//上一帧Actor
	IEnemyInterface* LastActor;
	//当前一帧Actor
	IEnemyInterface* ThisActor;

	UPROPERTY(EditDefaultsOnly,Category="Input")
	TObjectPtr<UAuraInputConfig> InputActions;

	UPROPERTY()
	TObjectPtr<UAuraAbilitySystemComponent> AuraAbilitySystemComponent;
	
	UAuraAbilitySystemComponent* GetASC();
	
	FVector CachedDestination=FVector::ZeroVector;
	float FollowTime = 0.f;
	float ShortPressThreshold=0.5f;
	bool bAutoRunning = false;
	bool bTargeting = false;

	UPROPERTY(EditDefaultsOnly)
	float AutoRunningAcceptRadius = 50.f;
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USplineComponent> Spline;
	
	void AutoRun();

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UDamageWidgetComponent> DamageWidgetComponentClass;
};
