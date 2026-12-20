#include "DHSettlement.h"
#include "Components/SplineComponent.h"
#include "../Characters/DHCivilian.h"
#include "Engine/World.h"

ADHSettlementPoint::ADHSettlementPoint()
{
    Path = CreateDefaultSubobject<USplineComponent>(TEXT("Path"));
    SetRootComponent(Path);
    CivilianClass = ADHCivilian::StaticClass();
}

void ADHSettlementPoint::BeginPlay()
{
    Super::BeginPlay();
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
    Resident = GetWorld()->SpawnActorDeferred<ADHCivilian>(CivilianClass, Pose, this, nullptr,
        ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
    if (Resident)
    {
        Resident->AssignRoute(Path, bSeat);
        Resident->FinishSpawning(Pose);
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
