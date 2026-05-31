// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "InputActionValue.h"
#include "BaseCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent; 
class UInputMappingContext;
class UInputAction;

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

protected:
	virtual void BeginPlay() override;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void Throw(const FInputActionValue& Value);


	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	int32 CountOnPaint = 0;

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

	/**Balloon */

	UPROPERTY(EditAnywhere, Category = "Combat")
	TSubclassOf<class ABalloon> BalloonClass;

	//max health
	UPROPERTY(EditAnywhere, Category = "Health")
	float MaxHealth = 100.f;

	// חיים נוכחיים
	UPROPERTY(VisibleAnywhere, Category = "Health")
	float CurrentHealth;

	//max health
	UPROPERTY(EditAnywhere, Category = "Ammo")
	int32 MaxAmmo = 30;

	// חיים נוכחיים
	UPROPERTY(VisibleAnywhere, Category = "Ammo")
	int32 CurrentAmmo=10;
};
