// Fill out your copyright notice in the Description page of Project Settings.


#include "FinishZone.h"
#include "Components/BoxComponent.h"
#include "../Character/BaseCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
AFinishZone::AFinishZone()
{
    PrimaryActorTick.bCanEverTick = false;

    // יצירת קופסת ההתנגשות של השער
    CollisionComp = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionComp"));
    SetRootComponent(CollisionComp);

    // הגדרת גודל בסיסי (למשל קו סיום רחב)
    CollisionComp->SetBoxExtent(FVector(150.f, 150.f, 50.f));
    CollisionComp->SetCollisionProfileName(TEXT("Trigger"));

    // חיבור אירוע ה-Overlap
    CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &AFinishZone::OnOverlapBegin);


}

// Called when the game starts or when spawned
void AFinishZone::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AFinishZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AFinishZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)

{
    if (OtherActor && OtherActor != this)
    {
        // ניסיון "להמיר" את האקטור שדרך עלינו לקלאס של הדמות שלך
        ABaseCharacter* PlayerCharacter = Cast<ABaseCharacter>(OtherActor);

        // אם ה-Cast הצליח, זה אומר שזו בוודאות הדמות של השחקן!
        if (PlayerCharacter)
        {
            if (PlayerCharacter->GetHealth()>0){
                UE_LOG(LogTemp, Warning, TEXT("!!!!!!!!!!!!!!Player Win!!!!!!!!!!!!!!!!")); 
            }
            else {
                UE_LOG(LogTemp, Warning, TEXT("looooooooooooooooooooooooooooser"));

            }

            if (PlayerCharacter->GetCharacterMovement())
            {
                PlayerCharacter->GetCharacterMovement()->DisableMovement();
            }
        }
    }
}
