#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "GameFramework/Actor.h"
#include "DHSettlement.generated.h"

USTRUCT(BlueprintType)
struct DUNEHUNTER_API FDHNameRow : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FText DisplayName;
};

// A single point denotes a seat. Patrol and walking routes start at point zero.
UCLASS()
class DUNEHUNTER_API ADHSettlementPoint : public AActor
{
    GENERATED_BODY()

public:
    ADHSettlementPoint();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Settlement")
    TObjectPtr<class USplineComponent> Path;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Settlement")
    FName Purpose;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Settlement")
    TSubclassOf<class ADHCivilian> CivilianClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Settlement")
    TSubclassOf<class ADHTrooper> TrooperClass;

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
    UPROPERTY(Transient)
    TObjectPtr<APawn> Resident;
};
