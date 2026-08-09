// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "PaintSplatter.generated.h"

class UBoxComponent;
class UDecalComponent;

UCLASS()
class PAINTRUN_API APaintSplatter : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APaintSplatter();
	// פונקציה שתאפשר לבלון להגדיר את תכונות הכתם ברגע הפיצוץ
	void SetSplatterData(class UMaterialInterface* CustomMaterial, float CustomLifeSpan);
protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Paint")
	UStaticMeshComponent* MeshComp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Paint")
	UMaterialInterface* DefaultMaterial;
private:
	UPROPERTY(VisibleAnywhere, Category = "Splatter")
	USceneComponent* RootComp;

	UPROPERTY(VisibleAnywhere, Category = "Splatter")
	UBoxComponent* CollisionComp;






};
