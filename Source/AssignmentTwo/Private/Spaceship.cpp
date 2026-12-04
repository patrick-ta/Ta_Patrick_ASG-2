#include "Spaceship.h"

#include "AsgTwoGameMode.h"
#include "Components/SphereComponent.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "HealthComponent.h"
#include "Kismet/GameplayStatics.h"
#include "PaperFlipbookComponent.h"
#include "PlayerCharacter.h"
#include "ScreenWrapComponent.h"
#include "Sound/SoundBase.h"
#include "SpaceshipProjectile.h"

ASpaceship::ASpaceship()
{
	PrimaryActorTick.bCanEverTick = true;

	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->InitSphereRadius(40.f);
	Collision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Collision->SetGenerateOverlapEvents(true);
	SetRootComponent(Collision);

	Flipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook"));
	Flipbook->SetupAttachment(Collision);
	Flipbook->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Flipbook->SetRelativeLocation(FVector(0.f, -3.f, 0.f));
}

void ASpaceship::BeginPlay()
{
	Super::BeginPlay();

	Collision->OnComponentBeginOverlap.AddDynamic(this, &ASpaceship::OnOverlap);

	if (!UScreenWrapComponent::GetViewBounds(this, GetActorLocation().Y, BoundsMin, BoundsMax))
	{
		Destroy();
		return;
	}

	HorizontalDirection = GetActorLocation().X < (BoundsMin.X + BoundsMax.X) * 0.5f ? 1.f : -1.f;
	DirectionTimer = DirectionChangeInterval;
	FireTimer = FireInterval;
}

void ASpaceship::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	DirectionTimer -= DeltaTime;
	if (DirectionTimer <= 0.f)
	{
		DirectionTimer = DirectionChangeInterval;
		VerticalDirection = FMath::RandRange(-1, 1);
	}

	FVector Location = GetActorLocation();
	Location.X += HorizontalDirection * Speed * DeltaTime;
	Location.Z += VerticalDirection * VerticalSpeed * DeltaTime;
	Location.Z = FMath::Clamp(Location.Z, BoundsMin.Y, BoundsMax.Y);
	SetActorLocation(Location);

	UpdateAim();

	FireTimer -= DeltaTime;
	if (FireTimer <= 0.f)
	{
		FireTimer = FireInterval;
		Shoot();
	}

	if ((HorizontalDirection > 0.f && Location.X > BoundsMax.X + ExitMargin) || (HorizontalDirection < 0.f && Location.X < BoundsMin.X - ExitMargin))
	{
		Destroy();
	}
}

void ASpaceship::Shoot()
{
	if (!ProjectileClass)
	{
		return;
	}

	FVector Direction = AimDirection;
	const float Angle = FMath::Atan2(Direction.Z, Direction.X) + FMath::DegreesToRadians(FMath::FRandRange(-AimSpreadDegrees, AimSpreadDegrees));
	Direction = FVector(FMath::Cos(Angle), 0.f, FMath::Sin(Angle));

	FActorSpawnParameters Params;
	Params.Owner = this;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ASpaceshipProjectile* Projectile = GetWorld()->SpawnActor<ASpaceshipProjectile>(ProjectileClass, GetActorLocation() + Direction * MuzzleOffset, FRotator::ZeroRotator, Params);
	if (Projectile)
	{
		Projectile->SetDirection(Direction);
	}

	if (FireSound)
	{
		UGameplayStatics::PlaySound2D(this, FireSound);
	}
}

void ASpaceship::UpdateAim()
{
	AimDirection = FVector(HorizontalDirection, 0.f, 0.f);

	if (const APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0))
	{
		const FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
		const FVector Planar(ToPlayer.X, 0.f, ToPlayer.Z);
		if (!Planar.IsNearlyZero())
		{
			AimDirection = Planar.GetSafeNormal();
		}
	}

	SetActorRotation(FRotator(FMath::RadiansToDegrees(FMath::Atan2(AimDirection.Z, AimDirection.X)), 0.f, 0.f));
}

void ASpaceship::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bHit || !OtherActor)
	{
		return;
	}

	if (UHealthComponent* Health = OtherActor->FindComponentByClass<UHealthComponent>())
	{
		Health->ApplyDamage(1);
		return;
	}

	if (!Cast<APlayerCharacter>(OtherActor->GetOwner()))
	{
		return;
	}

	bHit = true;

	if (AAsgTwoGameMode* GameMode = GetWorld()->GetAuthGameMode<AAsgTwoGameMode>())
	{
		GameMode->AddScore(Points);
	}

	if (DestroySound)
	{
		UGameplayStatics::PlaySound2D(this, DestroySound);
	}

	OtherActor->Destroy();
	Destroy();
}