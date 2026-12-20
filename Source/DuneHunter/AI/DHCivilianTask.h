#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "DHCivilianTask.generated.h"

class UBehaviorTree;

UENUM()
enum class EDHCivilianAction : uint8
{
    React,
    Sit,
    Walk
};

UCLASS()
class DUNEHUNTER_API UDHCivilianTask : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UDHCivilianTask();
    static UBehaviorTree* BuildTree(UObject* Outer);
    static const FName WaypointKey;
    static const FName DestinationKey;

    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
    virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

private:
    UPROPERTY()
    EDHCivilianAction Action = EDHCivilianAction::Walk;
};
