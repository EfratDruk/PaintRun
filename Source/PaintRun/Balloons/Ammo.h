// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Ammo.generated.h"

class USphereComponent;
class UStaticMeshComponent;
UCLASS()
class PAINTRUN_API AAmmo : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default alues for this actor's properties
	AAmmo();

protected:
	// Called when the game starts or when spawned

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USphereComponent* CollisionComp;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UStaticMeshComponent* PickupMesh;

    // כמה בלונים השחקן יקבל כשהוא יאסוף את הפריט הזה
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ammo")
    int32 AmmoAmountToGive = 5;

    UFUNCTION(Category = "Ammo")
    virtual void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult);
};