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
	
    ProjectileMovement->InitialSpeed = 0.f;
	ProjectileMovement->MaxSpeed = 5000.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bShouldBounce = false;
} 

void ABalloon::BeginPlay()
{
    Super::BeginPlay();

    //-------------------------adding------------------
    if (GetOwner())
    {
        CollisionComp->IgnoreActorWhenMoving(GetOwner(), true);
        
        
            SpawnCharLocation = GetOwner()->GetActorLocation();
        
    }
    if (ProjectileMovement)
    {
        
        FRotator LaunchRotation = GetOwner() ? GetOwner()->GetActorRotation() : GetActorRotation();
       
        LaunchRotation.Roll = 0.f;

        if (BalloonType == EBalloonType::Special)
        {
            LaunchRotation.Pitch = 15.f;
            FVector LaunchDirection = LaunchRotation.Vector();  
            ProjectileMovement->ProjectileGravityScale = 2.f;
            ProjectileMovement->Velocity = LaunchDirection * 1500.f;
        }
        else
        {
            LaunchRotation.Pitch = DefaultUpwardAngle;
            FVector LaunchDirection = LaunchRotation.Vector(); 
            ProjectileMovement->Velocity = LaunchDirection * DefaultLaunchSpeed;
            ProjectileMovement->ProjectileGravityScale = DefaultGravityScale;
            ProjectileMovement->Velocity = LaunchDirection * DefaultLaunchSpeed; 
        }
    }
}

void ABalloon::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	UE_LOG(LogTemp, Warning, TEXT("hit"));
	
    if (OtherActor && OtherActor != this && OtherActor != GetOwner())
    {
        if (GetWorld() && (PaintMaterial || SpecialPaintMaterial))
        {
            FVector HitLocation = Hit.ImpactPoint;
            FRotator DefaultRotation = FRotator::ZeroRotator;
            FActorSpawnParameters SpawnParams;
            SpawnParams.Instigator = GetInstigator();
            //-------
            AActor* HitFloor = Hit.GetActor();
         //   FVector FloorLocation = HitFloor ? HitFloor->GetActorLocation() : HitLocation;
           //------
           if (BalloonType == EBalloonType::Special && GetOwner())
            {
                FVector CharacterLocation = SpawnCharLocation;
                CharacterLocation.Z = Hit.ImpactPoint.Z;
                HitLocation = (Hit.ImpactPoint + CharacterLocation) * 0.5f;
                FVector Direction = (Hit.ImpactPoint - CharacterLocation).GetSafeNormal();
                DefaultRotation = Direction.Rotation();
                DefaultRotation.Pitch = 0.f; 
                DefaultRotation.Roll = 0.f;
            
            //----
              // בלון רגיל: נותנים לו את הסיבוב של הרצפה כדי שלא ייצא מהצדדים בפניות!
              if (HitFloor)
             {
                  DefaultRotation = HitFloor->GetActorRotation();
               }
           }
           else
           {
               if (HitFloor)
               {
                   DefaultRotation = HitFloor->GetActorRotation();
                   HitLocation.Y = HitFloor->GetActorLocation().Y;
                   // HitLocation.Y = FloorLocation.Y;
               }
           }
            //-------
            APaintSplatter* SpawnedSplatter = GetWorld()->SpawnActor<APaintSplatter>(PaintSplatterClass, HitLocation, DefaultRotation, SpawnParams);
            if (SpawnedSplatter)
            {
                if (BalloonType == EBalloonType::Special)
                {
                    SpawnedSplatter->SetSplatterData(SpecialPaintMaterial, 15.f);


                    FVector CharacterLocation = SpawnCharLocation;
                    CharacterLocation.Z = Hit.ImpactPoint.Z;
                    float Distance = FVector::Dist(CharacterLocation, Hit.ImpactPoint);

     
                    float TargetScaleX = Distance / 200.f;

             
                    SpawnedSplatter->SetActorScale3D(FVector(TargetScaleX, 4.66901f, 1.0f));

                    UE_LOG(LogTemp, Warning, TEXT("!!! Special Balloon Mesh Stretched !!!"));
                }
                else 
                {
                    SpawnedSplatter->SetSplatterData(PaintMaterial, DecalLifeSpan);

                    SpawnedSplatter->SetActorScale3D(FVector(1.0f, 4.66901f, 1.0f));

                    UE_LOG(LogTemp, Warning, TEXT("!!! Regular Balloon Mesh Spawned !!!"));
                }

            }
        }    
        Destroy();
    }
}




