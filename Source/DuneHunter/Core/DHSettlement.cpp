#include "DHSettlement.h"
#include "Components/SplineComponent.h"

ADHSettlementPoint::ADHSettlementPoint()
{
    Path = CreateDefaultSubobject<USplineComponent>(TEXT("Path"));
    SetRootComponent(Path);
}
