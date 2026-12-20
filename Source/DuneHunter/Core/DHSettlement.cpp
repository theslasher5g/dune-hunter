#include "DHSettlement.h"
#include "Components/SplineComponent.h"
#include "../Characters/DHCivilian.h"
#include "../Characters/DHTrooper.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"

ADHSettlementPoint::ADHSettlementPoint()
{
    Path = CreateDefaultSubobject<USplineComponent>(TEXT("Path"));
    SetRootComponent(Path);
    CivilianClass = ADHCivilian::StaticClass();
    TrooperClass = ADHTrooper::StaticClass();
}

void ADHSettlementPoint::BeginPlay()
{
    Super::BeginPlay();
    if (HasAuthority() && Purpose == TEXT("Patrol") && TrooperClass && Path->GetNumberOfSplinePoints() >= 2)
    {
        const FVector Origin = Path->GetLocationAtSplinePoint(0, ESplineCoordinateSpace::World);
        const FVector Next = Path->GetLocationAtSplinePoint(1, ESplineCoordinateSpace::World);
        const auto* Capsule = TrooperClass.GetDefaultObject()->GetCapsuleComponent();
        constexpr float FloorClearance = 2.f;
        const FVector Lift = FVector::UpVector * (Capsule->GetScaledCapsuleHalfHeight() + FloorClearance);
        const FTransform Transform((Next - Origin).Rotation(), Origin + Lift);
        ADHTrooper* Guard = GetWorld()->SpawnActorDeferred<ADHTrooper>(TrooperClass, Transform, this,
            nullptr, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
        if (Guard)
        {
            Resident = Guard;
            Guard->AssignPath(Path);
            Guard->FinishSpawning(Transform);
        }
        return;
    }
    const bool bSeat = Purpose == TEXT("Seat");
    if (!HasAuthority() || !CivilianClass || (!bSeat && Purpose != TEXT("Walk"))
        || Path->GetNumberOfSplinePoints() < (bSeat ? 1 : 2))
    {
        return;
    }
    const FVector Start = Path->GetLocationAtSplinePoint(0, ESplineCoordinateSpace::World);
    const ADHCivilian* Defaults = CivilianClass.GetDefaultObject();
    const FVector Position = Start + FVector::UpVector * Defaults->SpawnHeight(bSeat);
    const FTransform Pose(GetActorRotation(), Position);
    ADHCivilian* Civilian = GetWorld()->SpawnActorDeferred<ADHCivilian>(CivilianClass, Pose, this, nullptr,
        ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
    if (Civilian)
    {
        Resident = Civilian;
        Civilian->AssignRoute(Path, bSeat);
        Civilian->FinishSpawning(Pose);
    }
}

void ADHSettlementPoint::EndPlay(const EEndPlayReason::Type Reason)
{
    if (IsValid(Resident))
    {
        Resident->Destroy();
    }
    Super::EndPlay(Reason);
}
