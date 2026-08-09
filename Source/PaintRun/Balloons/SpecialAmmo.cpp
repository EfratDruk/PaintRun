// Fill out your copyright notice in the Description page of Project Settings.


#include "SpecialAmmo.h"
#include "../Character/BaseCharacter.h"

void ASpecialAmmo::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    ABaseCharacter* Player = Cast<ABaseCharacter>(OtherActor);

    if (Player)
    {
        Player->AddSpecialAmmo(3);

        Destroy();
    }
}
