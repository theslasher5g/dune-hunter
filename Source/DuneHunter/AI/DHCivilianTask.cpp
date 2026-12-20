#include "DHCivilianTask.h"
#include "../Characters/DHCivilian.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Int.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "BehaviorTree/Composites/BTComposite_Selector.h"

const FName UDHCivilianTask::WaypointKey(TEXT("Waypoint"));
const FName UDHCivilianTask::DestinationKey(TEXT("Destination"));

UDHCivilianTask::UDHCivilianTask()
{
    bNotifyTick = true;
}

UBehaviorTree* UDHCivilianTask::BuildTree(UObject* Outer)
{
    // Construct transient assets so a clean checkout needs no binary behavior tree.
    UBehaviorTree* Tree = NewObject<UBehaviorTree>(Outer);
    UBlackboardData* Data = NewObject<UBlackboardData>(Tree);
    Tree->BlackboardAsset = Data;
    FBlackboardEntry& Index = Data->Keys.AddDefaulted_GetRef();
    Index.EntryName = WaypointKey;
    Index.KeyType = NewObject<UBlackboardKeyType_Int>(Data);
    FBlackboardEntry& Destination = Data->Keys.AddDefaulted_GetRef();
    Destination.EntryName = DestinationKey;
    Destination.KeyType = NewObject<UBlackboardKeyType_Vector>(Data);

    UBTComposite_Selector* Selector = NewObject<UBTComposite_Selector>(Tree);
    Tree->RootNode = Selector;
    for (const EDHCivilianAction Mode : {EDHCivilianAction::React, EDHCivilianAction::Sit, EDHCivilianAction::Walk})
    {
        UDHCivilianTask* Task = NewObject<UDHCivilianTask>(Tree);
        Task->Action = Mode;
        Selector->Children.AddDefaulted_GetRef().ChildTask = Task;
    }
    return Tree;
}

static ADHCivilian* GetResident(UBehaviorTreeComponent& Tree)
{
    return Tree.GetAIOwner() ? Cast<ADHCivilian>(Tree.GetAIOwner()->GetPawn()) : nullptr;
}

EBTNodeResult::Type UDHCivilianTask::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8*)
{
    const ADHCivilian* Resident = GetResident(OwnerComp);
    return Resident && Resident->ChooseAction() == Action ? EBTNodeResult::InProgress : EBTNodeResult::Failed;
}

void UDHCivilianTask::TickTask(UBehaviorTreeComponent& OwnerComp, uint8*, float DeltaSeconds)
{
    ADHCivilian* Resident = GetResident(OwnerComp);
    UBlackboardComponent* Board = OwnerComp.GetBlackboardComponent();
    if (!Resident || !Board || Resident->ChooseAction() != Action)
    {
        // End this selector pass and re-evaluate priorities from the root.
        FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
        return;
    }
    Resident->PerformAction(Action, *Board, DeltaSeconds);
}
