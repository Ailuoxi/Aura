// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/AuraPlayerController.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AuraGameplayTags.h"
#include "NavigationPath.h"
#include "NavigationSystem.h"
#include "../../../../../../../Plugins/EnhancedInput/Source/EnhancedInput/Public/EnhancedInputSubsystems.h"
#include "../../../../../../../Plugins/EnhancedInput/Source/EnhancedInput/Public/EnhancedInputComponent.h"
#include "../../../../../../../Plugins/EnhancedInput/Source/EnhancedInput/Public/InputActionValue.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "Components/SplineComponent.h"
#include "GameFramework/Character.h"
#include "Input/AuraInputComponent.h"
#include "Interaction/EnemyInterface.h"
#include "UI/Widget/DamageWidgetComponent.h"


AAuraPlayerController::AAuraPlayerController()
{
	bReplicates = true;
	
	Spline = CreateDefaultSubobject<USplineComponent>("Spline");
}

void AAuraPlayerController::ShowDamageText_Implementation(float Damage, ACharacter* TargetCharacter)
{
	if (IsValid(TargetCharacter)&&DamageWidgetComponentClass)
	{
		UDamageWidgetComponent* DamageText = NewObject<UDamageWidgetComponent>(TargetCharacter,DamageWidgetComponentClass);
		DamageText->RegisterComponent();
		DamageText->AttachToComponent(TargetCharacter->GetRootComponent(),FAttachmentTransformRules::KeepRelativeTransform);
        DamageText->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		DamageText->SetDamageText(Damage);
		
	}
}

void AAuraPlayerController::BeginPlay()
{
	Super::BeginPlay();
	check(AuraContext);

	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (Subsystem)
	{
		Subsystem->AddMappingContext(AuraContext, 0);
	}
	

	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;

	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);
}

void AAuraPlayerController::SetupInputComponent()
{
     Super::SetupInputComponent();

	UAuraInputComponent* AuraInputCompnent = CastChecked<UAuraInputComponent>(InputComponent);
	AuraInputCompnent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AAuraPlayerController::Move);
	AuraInputCompnent->BindAction(ShiftAction, ETriggerEvent::Started, this, &AAuraPlayerController::ShiftPressed);
	AuraInputCompnent->BindAction(ShiftAction, ETriggerEvent::Completed, this, &AAuraPlayerController::ShiftReleased);

	AuraInputCompnent->BindAbilityActions(InputActions,this,&ThisClass::PressedFunc,&ThisClass::ReleasedFunc,&ThisClass::HeldFunc);
	
}

void AAuraPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	CursorTrace();
	AutoRun();
}

void AAuraPlayerController::AutoRun()
{
	if (bAutoRunning == false) return;
	if (APawn* ControlPawn = GetPawn())
	{
		FVector Location = Spline->FindLocationClosestToWorldLocation(ControlPawn->GetActorLocation(), ESplineCoordinateSpace::World);
		FVector Direction = Spline->FindDirectionClosestToWorldLocation(Location,ESplineCoordinateSpace::World);
		ControlPawn->AddMovementInput(Direction);
		float DistanceToDestination = (CachedDestination-Location).Length();
		if (DistanceToDestination<=AutoRunningAcceptRadius)
		{
			bAutoRunning = false;
		}
	}
}

void AAuraPlayerController::CursorTrace()
{
	GetHitResultUnderCursor(ECC_Visibility, false,HitResult);
	if (!HitResult.bBlockingHit) return;

	LastActor = ThisActor;
	ThisActor=Cast<IEnemyInterface>(HitResult.GetActor());
	
	if (ThisActor!=LastActor)
	{
		if (LastActor) LastActor->UnHighlightEnemy();
		if (ThisActor) ThisActor->HighlightEnemy();
	}
	// /*
	// * 有以下几种情况
	// * 1.上一帧和当前帧都是空的
	// *    -我们什么也不做
	// * 2.上一帧是空的，但是当前帧是有效的
	// *    -对当前帧的actor进行高亮
	// * 3.上一帧是有效的但是当前帧是空的
	// *    -对上一帧的actor取消高亮
	// * 4.上一帧和当前帧都是有效的，但是不一样
	// *    -上一帧取消高亮，当前帧高亮
	// * 5.上一帧和当前帧一样
	// *    -什么也不做
	// */
	// if (LastActor == nullptr)
	// {
	// 	if (ThisActor != nullptr)
	// 	{
	// 		ThisActor->HighlightEnemy();
	// 	}
	// }
	// else {
	// 	if (ThisActor == nullptr)
	// 	{
	// 		LastActor->UnHighlightEnemy();
	// 	}
	// 	else {
	// 		if (LastActor != ThisActor)
	// 		{
	// 			LastActor->UnHighlightEnemy();
	// 			ThisActor->HighlightEnemy();
	// 		}
	// 	}
	// }
}

UAuraAbilitySystemComponent* AAuraPlayerController::GetASC()
{
	if (AuraAbilitySystemComponent==nullptr)
	{
		AuraAbilitySystemComponent = Cast<UAuraAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn<APawn>()));
		return AuraAbilitySystemComponent;
	}
	return AuraAbilitySystemComponent;
}


void AAuraPlayerController::Move(const struct FInputActionValue& Value)
{
	FVector2D MoveDirection = Value.Get<FVector2D>();

	FRotator Rotation = GetControlRotation();
	FRotator YawRotation = FRotator(0.f, Rotation.Yaw, 0.f);
	FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	if(APawn* ControlledPawn = GetPawn())
	{
		ControlledPawn->AddMovementInput(ForwardDirection, MoveDirection.Y);
		ControlledPawn->AddMovementInput(RightDirection, MoveDirection.X);
	}
}

void AAuraPlayerController::PressedFunc(FGameplayTag Tag)
{
	if (Tag.MatchesTagExact(FAuraGameplayTags::Get().Input_LMB))
	{
		bTargeting = ThisActor ? true : false;
		bAutoRunning = false;
	}
}

void AAuraPlayerController::ReleasedFunc(FGameplayTag Tag)
{
	if (!Tag.MatchesTagExact(FAuraGameplayTags::Get().Input_LMB))
	{
		if (GetASC())
		{
			GetASC()->AbilityInputTagReleased(Tag);
		}
		return;
	}
	if (bTargeting||bShiftPressed)
	{
		if (GetASC())
		{
			GetASC()->AbilityInputTagReleased(Tag);
		}
		return;
	}
	else
	{  
		APawn* ControlPawn = GetPawn();
		if (FollowTime <= ShortPressThreshold && ControlPawn)
		{
			FVector ProjectedPoint;
			const bool bOnNavMesh = UNavigationSystemV1::K2_ProjectPointToNavigation(
				this, CachedDestination, ProjectedPoint,
				nullptr, nullptr,                  
				FVector(200.f, 200.f, 400.f));     
			if (bOnNavMesh)
			{
				CachedDestination = ProjectedPoint;   // 用吸附后的点
			}
			if (UNavigationPath* Path = UNavigationSystemV1::FindPathToLocationSynchronously(
			this, ControlPawn->GetActorLocation(), CachedDestination))
			{
				Spline->ClearSplinePoints();
				for(FVector LocPoint: Path->PathPoints)
				{
					Spline->AddSplinePoint(LocPoint,ESplineCoordinateSpace::World);
				}
				if (Path->PathPoints.Num()!=0) CachedDestination = Path->PathPoints[Path->PathPoints.Num()-1];
				bAutoRunning = true;
			}
		}
		FollowTime = 0.f;
		bTargeting = false;
	}
}

void AAuraPlayerController::HeldFunc(FGameplayTag Tag)
{
	if (!Tag.MatchesTagExact(FAuraGameplayTags::Get().Input_LMB))
	{
		if (GetASC())
		{
			GetASC()->AbilityInputTagHeld(Tag);
		}
		return;
	}
	if (bTargeting||bShiftPressed)
	{
		if (GetASC())
		{
			GetASC()->AbilityInputTagHeld(Tag);
		}
		return;
	}
	else
	{
		FollowTime += GetWorld()->DeltaTimeSeconds;
		
		if (HitResult.bBlockingHit)
		{
			CachedDestination = HitResult.ImpactPoint;
			
		}
		if (APawn* ControlPawn = GetPawn())
		{
			FVector Derection =CachedDestination - ControlPawn->GetActorLocation();
			ControlPawn->AddMovementInput(Derection);
		}
	}
}
