#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "DHBounty.generated.h"

USTRUCT(BlueprintType)
struct DUNEHUNTER_API FDHBounty : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FText Alias;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FName Location;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FName Faction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="0"))
    int32 Reward = 0;
};
