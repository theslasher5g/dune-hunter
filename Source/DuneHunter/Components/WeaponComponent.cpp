#include "WeaponComponent.h"
#include "HealthComponent.h"
#include "../Weapons/DHBlasterBolt.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/DamageType.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/AISense_Hearing.h"
#include "UObject/ConstructorHelpers.h"

UWeaponComponent::UWeaponComponent()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Body(TEXT("/Engine/BasicShapes/Cube.Cube"));
    SetStaticMesh(Body.Object);
    SetRelativeScale3D(FVector(0.48, 0.09, 0.12));
    SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SetCanEverAffectNavigation(false);
    BoltClass = ADHBlasterBolt::StaticClass();
    DamageType = UDamageType::StaticClass();
}

bool UWeaponComponent::Fire(const FVector& ViewOrigin, const FVector& ViewDirection)
{
    UWorld* World = GetWorld();
    APawn* Shooter = Cast<APawn>(GetOwner());
    if (!World || !Shooter || !Shooter->HasAuthority() || ViewDirection.IsNearlyZero()
        || World->GetTimeSeconds() < NextShotTime)
    {
        return false;
    }
    const UHealthComponent* Health = Shooter->FindComponentByClass<UHealthComponent>();
    if (Health && !Health->IsAlive())
    {
        return false;
    }
    NextShotTime = World->GetTimeSeconds() + ShotInterval;

    // The camera picks the aim point. Only the physical firing path deals damage.
    FCollisionQueryParams Query(SCENE_QUERY_STAT(DHBlaster), false, Shooter);
    const FVector Forward = ViewDirection.GetSafeNormal();
    const FVector FarPoint = ViewOrigin + Forward * Range;
    FHitResult Sight;
    const bool bSightHit = World->LineTraceSingleByChannel(Sight, ViewOrigin, FarPoint, ECC_Visibility, Query);
    const FVector Muzzle = GetComponentLocation() + GetForwardVector() * BarrelLength;
    UAISense_Hearing::ReportNoiseEvent(World, Muzzle, NoiseLoudness, Shooter, 0.f, TEXT("Blaster"));
    const FVector Aim = bSightHit ? Sight.ImpactPoint : FarPoint;
    const FVector Direction = FVector::DotProduct(Aim - Muzzle, Forward) > 0.0
        ? (Aim - Muzzle).GetSafeNormal() : Forward;

    FHitResult Hit;
    const FVector Chest(Shooter->GetActorLocation().X, Shooter->GetActorLocation().Y, GetComponentLocation().Z);
    const bool bBarrelBlocked = World->LineTraceSingleByChannel(Hit, Chest, Muzzle, ECC_Visibility, Query);
    const FVector End = Muzzle + Direction * Range;
    const bool bHit = bBarrelBlocked || World->LineTraceSingleByChannel(Hit, Muzzle, End, ECC_Visibility, Query);
    const FVector Start = bBarrelBlocked ? Chest : Muzzle;
    const FVector Impact = bHit ? Hit.ImpactPoint : End;
    if (BoltClass && !Start.Equals(Impact))
    {
        if (ADHBlasterBolt* Bolt = World->SpawnActor<ADHBlasterBolt>(BoltClass, Start, (Impact - Start).Rotation()))
        {
            Bolt->Launch(Impact);
        }
    }
    if (bHit && Hit.GetActor())
    {
        UGameplayStatics::ApplyPointDamage(Hit.GetActor(), Damage, (Impact - Start).GetSafeNormal(),
            Hit, Shooter->GetController(), Shooter, DamageType);
    }
    return true;
}
