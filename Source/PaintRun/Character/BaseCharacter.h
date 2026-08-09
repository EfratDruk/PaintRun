// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "InputActionValue.h"
#include "../Balloons/Balloon.h"
#include "BaseCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent; 
class UInputMappingContext;
class UInputAction;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBalloonChanged, EBalloonType, NewBalloonType);

UCLASS()
class PAINTRUN_API ABaseCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ABaseCharacter();

	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION(BlueprintCallable)
	void SpawnBalloon();

	UFUNCTION()
	void IncreaseCountOnPaint();
	void decreaseCountOnPaint();
	float GetHealth();
	void AddAmmo(int32 Amount);
	UFUNCTION(BlueprintCallable)
	void AddSpecialAmmo(int32 Amount);

	UFUNCTION(BlueprintImplementableEvent, Category = "Win")
	void HandleWin();

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnBalloonChanged OnBalloonChanged;
protected:
	virtual void BeginPlay() override;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void Throw(const FInputActionValue& Value);


	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	int32 CountOnPaint = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health")
	float MaxHealth = 100.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
	float CurrentHealth;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ammo")
	int32 MaxAmmo = 30;

	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ammo")
	int32 CurrentAmmo = 10;


	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	int32 SpecialAmmo = 3;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	bool bUseSpecialBalloon = false;

	void ToggleBalloonType();

	UFUNCTION(BlueprintImplementableEvent, Category = "Health")
	void HandleDeath();


private:
	/** Camera */
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	UCameraComponent* ViewCamera;

	/** Input */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* ThrowAction;

	UPROPERTY(EditAnywhere, Category = "Animation")
	UAnimMontage* ThrowMontage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* ToggleBalloonAction;

	/**Balloon */

	UPROPERTY(EditAnywhere, Category = "Combat")
	TSubclassOf<class ABalloon> BalloonClass;


};
