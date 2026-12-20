#pragma once

#include "CoreMinimal.h"
#include "EnvironmentQuery/EnvQueryGenerator.h"
#include "DHCoverGenerator.generated.h"

// The settlement floor is flat. Check walkable straight segments without a baked navmesh.
UCLASS()
class DUNEHUNTER_API UDHCoverGenerator : public UEnvQueryGenerator
{
    GENERATED_BODY()

public:
    UDHCoverGenerator(const FObjectInitializer& ObjectInitializer);
    virtual void GenerateItems(FEnvQueryInstance& QueryInstance) const override;
};
