#include "Ammo.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "../Character/BaseCharacter.h" 

AAmmo::AAmmo()
{
    PrimaryActorTick.bCanEverTick = false;

    CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComp"));
    CollisionComp->InitSphereRadius(50.f);
    CollisionComp->SetCollisionProfileName(TEXT("Trigger"));
    RootComponent = CollisionComp;

    PickupMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupMesh"));
    PickupMesh->SetupAttachment(RootComponent);

    CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &AAmmo::OnOverlapBegin);
}

 void AAmmo::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    if (OtherActor && OtherActor != this)
    {
        ABaseCharacter* Player = Cast<ABaseCharacter>(OtherActor);
        if (Player)
        {
            Player->AddAmmo(AmmoAmountToGive);

            Destroy();
        }
    }
}