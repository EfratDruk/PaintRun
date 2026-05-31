// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Balloon.generated.h"

class USphereComponent;
class UProjectileMovementComponent;

UCLASS()
class PAINTRUN_API ABalloon : public AActor
{
	GENERATED_BODY()
	
public:	
	ABalloon();
	
	//virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;
	UFUNCTION()//  חובה בשביל שהמנוע יזהה אותה בזמן ריצה
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);


	/*צבע על הרצפה */

	// משתנה שיאפשר לנו לבחור את חומר הצבע באדיטור
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	class UMaterialInterface* PaintDecalMaterial;

	// הגדרת הגודל של כתם הצבע
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	FVector DecalSize = FVector(64.f, 128.f, 128.f);

	// כמה זמן הכתם יישאר על הרצפה (בשניות)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	float DecalLifeSpan = 10.f;

	//actor
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	TSubclassOf<class APaintSplatter> PaintSplatterClass;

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
