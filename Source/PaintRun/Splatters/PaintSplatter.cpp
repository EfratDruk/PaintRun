// Fill out your copyright notice in the Description page of Project Settings.


#include "PaintSplatter.h"
#include "Kismet/GameplayStatics.h"
#include "PaintRun/Character/BaseCharacter.h"
#include "Components/DecalComponent.h"


APaintSplatter::APaintSplatter()
{
    PrimaryActorTick.bCanEverTick = false;



    CollisionComp = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionComp"));
    RootComp = CollisionComp;

    CollisionComp->SetBoxExtent(FVector(100.f, 100.f, 10.f));
    CollisionComp->SetCollisionProfileName(TEXT("Trigger"));
    CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &APaintSplatter::OnOverlapBegin);
    CollisionComp->OnComponentEndOverlap.AddDynamic(this, &APaintSplatter::OnOverlapEnd);
    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    MeshComp->SetupAttachment(RootComp);
    MeshComp->SetCollisionProfileName(TEXT("BlockAll"));
    MeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

}

void APaintSplatter::SetSplatterData(UMaterialInterface* CustomMaterial, float CustomLifeSpan)
{
    if (MeshComp && CustomMaterial) {
        MeshComp->SetMaterial(0, CustomMaterial);
    }
    SetLifeSpan(CustomLifeSpan);
}

void APaintSplatter::BeginPlay()
{
	Super::BeginPlay();
    if (MeshComp && DefaultMaterial) {
        MeshComp->SetMaterial(0, DefaultMaterial);
    }
    SetLifeSpan(10.f);
	
}

void APaintSplatter::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)

    {
        if (OtherActor && OtherActor!=this)
        {
            ABaseCharacter* PlayerCharacter = Cast<ABaseCharacter>(OtherActor);


            if (PlayerCharacter)
            {
                PlayerCharacter->IncreaseCountOnPaint();

                UE_LOG(LogTemp, Warning, TEXT("Player is ON the paint!"));
            }
        }
    }


void APaintSplatter::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
    {
        if (OtherActor)
        {
            ABaseCharacter* PlayerCharacter = Cast<ABaseCharacter>(OtherActor);

            if (PlayerCharacter)
            {
            
                UE_LOG(LogTemp, Warning, TEXT("player LEFT the paint!"));
                PlayerCharacter->decreaseCountOnPaint();
            }
        }
    
}



