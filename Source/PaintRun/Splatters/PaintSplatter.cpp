// Fill out your copyright notice in the Description page of Project Settings.


#include "PaintSplatter.h"
#include "Kismet/GameplayStatics.h"
#include "PaintRun/Character/BaseCharacter.h"
#include "Components/DecalComponent.h"


// Sets default values
APaintSplatter::APaintSplatter()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = false; // אין צורך ב-Tick, חוסך משאבים!

    // 1. יצירת רכיב השורש
    RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
    SetRootComponent(RootComp);

    // 2. יצירת קופסת ההתנגשות
    CollisionComp = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionComp"));
    CollisionComp->SetupAttachment(RootComp);

    // הפיכת הקופסה לשטוחה (רוחב ואורך 100, גובה קטן מאוד של 10 כדי שתשב על הרצפה)
    CollisionComp->SetBoxExtent(FVector(100.f, 100.f, 10.f));

   
    // הגדרת פרופיל התנגשות לטריגר (בודק רק נגיעות, לא חוסם)
    CollisionComp->SetCollisionProfileName(TEXT("Trigger"));

    // 3. יצירת ה-Decal הויזואלי
    DecalComp = CreateDefaultSubobject<UDecalComponent>(TEXT("DecalComp"));
    DecalComp->SetupAttachment(RootComp);
    DecalComp->DecalSize=FVector(10.f, 100.f, 100.f);
    DecalComp->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));
    // 4. חיבור האירועים לפונקציות שלנו
    CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &APaintSplatter::OnOverlapBegin);
    CollisionComp->OnComponentEndOverlap.AddDynamic(this, &APaintSplatter::OnOverlapEnd);
}

// Called when the game starts or when spawned
void APaintSplatter::BeginPlay()
{
	Super::BeginPlay();
	
    SetLifeSpan(10.f);
	
}

void APaintSplatter::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)

    {
        if (OtherActor && OtherActor!=this)
        {
            // ניסיון "להמיר" את האקטור שדרך עלינו לקלאס של הדמות שלך
            ABaseCharacter* PlayerCharacter = Cast<ABaseCharacter>(OtherActor);

            // אם ה-Cast הצליח, זה אומר שזו בוודאות הדמות של השחקן!
            if (PlayerCharacter)
            {
                PlayerCharacter->IncreaseCountOnPaint();
                // כאן נוכל לגשת למשתנה שנשמור אצל הדמות ולשנות אותו!
                // למשל: PlayerCharacter->bIsOnPaint = true;
                UE_LOG(LogTemp, Warning, TEXT("Player is ON the paint!"));
            }
        }
    }


void APaintSplatter::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
    {
        if (OtherActor)
        {
            // ניסיון "להמיר" את האקטור שדרך עלינו לקלאס של הדמות שלך
            ABaseCharacter* PlayerCharacter = Cast<ABaseCharacter>(OtherActor);

            // אם ה-Cast הצליח, זה אומר שזו בוודאות הדמות של השחקן!
            if (PlayerCharacter)
            {
                // כאן נוכל לגשת למשתנה שנשמור אצל הדמות ולשנות אותו!
                // למשל: PlayerCharacter->bIsOnPaint = true;
                UE_LOG(LogTemp, Warning, TEXT("player LEFT the paint!"));
                PlayerCharacter->decreaseCountOnPaint();
            }
        }
    
}


// Called every frame
//void APaintSplatter::Tick(float DeltaTime)
//{
//	Super::Tick(DeltaTime);
//
//}

