#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Spaceship.generated.h"

class USphereComponent;
class UPaperFlipbookComponent;
class UScreenWrapComponent;
class ASpaceshipProjectile;
class USoundBase;

UCLASS()
class ASSIGNMENTTWO_API ASpaceship : public AActor
{
	GENERATED_BODY()

public:
	ASpaceship();

	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> Collision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UPaperFlipbookComponent> Flipbook;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UScreenWrapComponent> ScreenWrap;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spaceship")
	TSubclassOf<ASpaceshipProjectile> ProjectileClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spaceship")
	float Speed = 200.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spaceship")
	float MaxAngleDegrees = 45.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spaceship")
	float FireInterval = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spaceship")
	float AimSpreadDegrees = 15.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spaceship")
	float MuzzleOffset = 40.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spaceship")
	int32 Points = 200;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spaceship")
	TObjectPtr<USoundBase> DestroySound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spaceship")
	TObjectPtr<USoundBase> FireSound;

private:
	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void Shoot();
	void UpdateAim();

	FVector MoveDirection = FVector(1.f, 0.f, 0.f);
	FVector AimDirection = FVector(1.f, 0.f, 0.f);
	float FireTimer = 0.f;
	bool bHit = false;
};