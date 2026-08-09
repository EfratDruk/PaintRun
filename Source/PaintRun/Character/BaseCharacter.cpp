// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseCharacter.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "../Balloons/Balloon.h"
#include "GameFramework/CharacterMovementComponent.h"

ABaseCharacter::ABaseCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength= 400.f;
	CameraBoom->bUsePawnControlRotation = true;

	ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ViewCamera"));
	ViewCamera->SetupAttachment(CameraBoom);
	ViewCamera->bUsePawnControlRotation = false;


}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller)) {
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())) {
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
	CurrentHealth = MaxHealth;
	
}


void ABaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();

	// 2. נבדוק האם הדמות נמצאת כרגע באוויר (קופצת/נופלת)
	bool bIsJumping = MoveComp ? MoveComp->IsFalling() : false;

	// 3. תנאי משולב: החיים ירדו רק אם המונה הוא 0 וגם אנחנו לא בקפיצה!
	if (CountOnPaint == 0 && !bIsJumping) {
		UE_LOG(LogTemp, Warning, TEXT("Current floor: %d"), CountOnPaint);


		// עכשיו הנזק הוא בדיוק 5 נקודות חיים בשנייה!
		CurrentHealth -= 8.0f * DeltaTime;

		// בדיקת הגנה: שלא נרד מתחת ל-0
		if (CurrentHealth < 0.f)
		{
			CurrentHealth = 0.f;
			// כאן נוכל לקרוא בעתיד לפונקציית מוות (Die)
			UE_LOG(LogTemp, Error, TEXT("PLAYER IS DEAD!"));
			HandleDeath(); 
	
			if (this->GetCharacterMovement())
			{
				this->GetCharacterMovement()->DisableMovement();
			}
		}

		// הדפסה זמנית ל-Log כדי שתראי את החיים יורדים בזמן אמת
		UE_LOG(LogTemp, Warning, TEXT("Current Health: %f"), CurrentHealth);
	}
}


void ABaseCharacter::ToggleBalloonType() {
	EBalloonType CurrentBalloonType;
	if (SpecialAmmo <= 0)
	{
		bUseSpecialBalloon = false;
		UE_LOG(LogTemp, Warning, TEXT("No special balloons available!"));
		return;
	}

	bUseSpecialBalloon = !bUseSpecialBalloon;
	switch (bUseSpecialBalloon)
	{case true:
		CurrentBalloonType = EBalloonType::Special;
		break;
	case false:
		CurrentBalloonType = EBalloonType::Default;
		break;
	}
	OnBalloonChanged.Broadcast(CurrentBalloonType);
	UE_LOG(LogTemp, Warning, TEXT("C++: Broadcasting Balloon Change!"));

	if (bUseSpecialBalloon)
	{
		UE_LOG(LogTemp, Warning, TEXT("Switched to: SPECIAL BALLOON"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Switched to: REGULAR BALLOON"));
	}
}
void ABaseCharacter::AddSpecialAmmo(int32 Amount)
{
	SpecialAmmo += Amount;
	UE_LOG(LogTemp, Warning, TEXT("Picked up %d Special Balloons! Total: %d"), Amount, SpecialAmmo);
}
void ABaseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// קפיצה
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// תנועה ומבט
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABaseCharacter::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABaseCharacter::Look);

		// זריקה
		EnhancedInputComponent->BindAction(ThrowAction, ETriggerEvent::Started, this, &ABaseCharacter::Throw);

		EnhancedInputComponent->BindAction(ToggleBalloonAction, ETriggerEvent::Started, this, &ABaseCharacter::ToggleBalloonType);

	}

}

void ABaseCharacter::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);


		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);


		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);


		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void ABaseCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{

		AddControllerYawInput(LookAxisVector.X);


		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void ABaseCharacter::Throw(const FInputActionValue& Value)
{
	if (ThrowMontage) {
		PlayAnimMontage(ThrowMontage);
		//UE_LOG(LogTemp, Warning, TEXT("Throw functionality is working!"));
		
	}


}

void ABaseCharacter::SpawnBalloon()
{	
	if (CurrentAmmo <= 0) {
		return;
	}// עכשיו מוסיפים את יצירת הבלון
	if (GetWorld() && BalloonClass)
	{
	
		FVector SpawnLocation = GetMesh()->GetSocketLocation(FName("Hand_Socket"));

//		FRotator SpawnRotation = GetControlRotation();
		FRotator SpawnRotation = GetActorRotation();

		// הגדרות למניעת התנגשות עם הדמות של עצמנו
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = GetInstigator();

		// יצירת הבלון!
		//ABalloon* SpawnedBalloon=GetWorld()->SpawnActor<ABalloon>(BalloonClass, SpawnLocation, SpawnRotation, SpawnParams);
		ABalloon* SpawnedBalloon = GetWorld()->SpawnActorDeferred<ABalloon>(
			BalloonClass,
			FTransform(SpawnRotation, SpawnLocation),
			this,
			GetInstigator(),
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn
		);
		if (SpawnedBalloon) {

		if (bUseSpecialBalloon && SpecialAmmo > 0)
		{
			SpawnedBalloon->BalloonType = EBalloonType::Special;

			// מורידים בלון אחד מהמלאי לאחר הירייה!
			SpecialAmmo--;

			// אם נגמרו הבלונים המיוחדים, מחזירים אוטומטית לבלון הרגיל
			if (SpecialAmmo <= 0)
			{
				bUseSpecialBalloon = false;
				UE_LOG(LogTemp, Warning, TEXT("Special balloons empty! Switched back to regular."));
			}
		}
		else
		{
			SpawnedBalloon->BalloonType = EBalloonType::Default;
			CurrentAmmo--;
		}
		SpawnedBalloon->FinishSpawning(FTransform(SpawnRotation, SpawnLocation));
			
		}
	}
}

void ABaseCharacter::IncreaseCountOnPaint()
{
	CountOnPaint++;
}

void ABaseCharacter::decreaseCountOnPaint()
{CountOnPaint--;

}
float ABaseCharacter::GetHealth() {
	return CurrentHealth;
}

void ABaseCharacter::AddAmmo(int32 Amount)
{
	CurrentAmmo += Amount;
	if (CurrentAmmo > MaxAmmo) {
		CurrentAmmo = MaxAmmo;
	}
}





