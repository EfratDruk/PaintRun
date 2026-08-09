// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Ammo.h"
#include "SpecialAmmo.generated.h"

/**
 * 
 */
UCLASS()
class PAINTRUN_API ASpecialAmmo : public AAmmo
{
	GENERATED_BODY()

public:
	virtual void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult) override;
	
};
