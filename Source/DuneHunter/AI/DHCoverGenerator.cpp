#include "DHCoverGenerator.h"
#include "../Characters/DHTrooper.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Point.h"
#include "EnvironmentQuery/EnvQueryTypes.h"

UDHCoverGenerator::UDHCoverGenerator(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
    ItemType = UEnvQueryItemType_Point::StaticClass();
}

void UDHCoverGenerator::GenerateItems(FEnvQueryInstance& QueryInstance) const
{
    const ADHTrooper* Guard = Cast<ADHTrooper>(QueryInstance.Owner.Get());
    if (!Guard)
    {
        return;
    }
    for (const float Radius : Guard->CoverRadii)
    {
        for (int32 Index = 0; Index < Guard->CoverSamples; ++Index)
        {
            const float Angle = 360.f * Index / Guard->CoverSamples;
            const FVector Offset = FVector::ForwardVector.RotateAngleAxis(Angle, FVector::UpVector) * Radius;
            const FVector Candidate = Guard->GetActorLocation() + Offset;
            if (Guard->IsCover(Candidate))
            {
                QueryInstance.AddItemData<UEnvQueryItemType_Point>(FNavLocation(Candidate));
            }
        }
    }
}
