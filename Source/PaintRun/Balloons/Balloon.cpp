// Fill out your copyright notice in the Description page of Project Settings.


#include "Balloon.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Components/DecalComponent.h"
#include "../Splatters/PaintSplatter.h"

ABalloon::ABalloon()
{
	PrimaryActorTick.bCanEverTick = true;

	CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComp"));
	SetRootComponent(CollisionComp);
	CollisionComp->SetSphereRadius(15.f);
	CollisionComp->BodyInstance.SetCollisionProfileName(TEXT("Projectile"));
	CollisionComp->OnComponentHit.AddDynamic(this, &ABalloon::OnHit);

	BalloonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BalloonMesh"));
	BalloonMesh->SetupAttachment(CollisionComp);
	
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->InitialSpeed = 2000.f;
	ProjectileMovement->MaxSpeed = 2000.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bShouldBounce = false;
} 

void ABalloon::BeginPlay()
{
    Super::BeginPlay();
}

void ABalloon::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	UE_LOG(LogTemp, Warning, TEXT("hit"));
	
    if (OtherActor && OtherActor != this && OtherActor != GetOwner())
    {
        if (GetWorld() && PaintDecalMaterial)
        {
            // המיקום שבו הבלון פגע
            FVector HitLocation = Hit.ImpactPoint;

            // הזווית של המשטח (כדי שהמדבקה תשב ישר על הרצפה או הקיר)
            //FRotator DecalRotation = Hit.ImpactNormal.Rotation();
         //   FRotator DecalRotation = Hit.ImpactNormal.GetSignVector().Rotation();
            FRotator DefaultRotation = FRotator::ZeroRotator;
            // יצירת כתם הצבע בעולם!
       /*     UGameplayStatics::SpawnDecalAtLocation(
                GetWorld(),
                PaintDecalMaterial,
                DecalSize,
                HitLocation,
                DecalRotation,
                DecalLifeSpan
            );*/

            // הגדרות יצירה בסיסיות
            FActorSpawnParameters SpawnParams;
            SpawnParams.Instigator = GetInstigator();

            // יצירת אקטור הכתם בעולם! קופסה ומדבקה יחד
            GetWorld()->SpawnActor<APaintSplatter>(PaintSplatterClass, HitLocation, DefaultRotation, SpawnParams);
        }
        

        // השמדת הבלון לאחר הפגיעה ויצירת הצבע
        Destroy();
    }
}



//void ABalloon::Tick(float DeltaTime)
//{
//	Super::Tick(DeltaTime);
//
//}

