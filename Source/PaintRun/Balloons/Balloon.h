// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Balloon.generated.h"

UENUM(BlueprintType)
enum class EBalloonType : uint8
{
	Default UMETA(DisplayName = "Default Color"),
	Special UMETA(DisplayName = "Special Turbo")
};

class USphereComponent;
class UProjectileMovementComponent;

UCLASS()
class PAINTRUN_API ABalloon : public AActor
{
	GENERATED_BODY()
	
public:	
	ABalloon();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Balloon Settings")
	EBalloonType BalloonType = EBalloonType::Special;

protected:
	virtual void BeginPlay() override;
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	FVector SpawnCharLocation;	

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	class UMaterialInterface* PaintMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	class UMaterialInterface* SpecialPaintMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	float DecalLifeSpan = 10.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	TSubclassOf<class APaintSplatter> PaintSplatterClass;



	//-------------------------Adding---------
	// to try in bkue print
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Balloon Physics | Default")
	float DefaultLaunchSpeed = 450.f;//600//450

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Balloon Physics | Default")
	float DefaultGravityScale = 5.0f;//4//5

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Balloon Physics | Default")
	float DefaultUpwardAngle = 0.5f;//0.05//10

	//-------------------------Adding---------
// to try in bLue print

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects | Special Carpet")
	float SpecialCarpetWidth = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects | Special Carpet")
	float SpecialCarpetProjectionDepth = 200.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects | Special Carpet")
	float SpecialCarpetCollisionHeight = 10.f;

private:
	//התנגשויות-קאפסול
	UPROPERTY(VisibleAnywhere)
	USphereComponent* CollisionComp;

	//מש-הצורה של הבלון
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* BalloonMesh;
	
	//המנוע-קשור לתעופה כח כבידה וכו
	UPROPERTY(VisibleAnywhere)
	UProjectileMovementComponent* ProjectileMovement;
};
