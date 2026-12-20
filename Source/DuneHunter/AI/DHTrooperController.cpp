#include "DHTrooperController.h"
#include "../Characters/DHTrooper.h"
#include "../Characters/DHPlayerCharacter.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "BehaviorTree/Composites/BTComposite_Selector.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISense_Hearing.h"
#include "Perception/AISense_Sight.h"

namespace
{
    const FName LastContact(TEXT("LastContact"));
}

ADHTrooperController::ADHTrooperController()
{
    Senses = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("GuardSenses"));
    SetPerceptionComponent(*Senses);
    Sight = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("Sight"));
    Sight->SightRadius = 1600.f;
    Sight->LoseSightRadius = 2050.f;
    Sight->PeripheralVisionAngleDegrees = 48.f;
    Sight->DetectionByAffiliation.bDetectNeutrals = true;
    Sight->DetectionByAffiliation.bDetectEnemies = true;
    Sight->DetectionByAffiliation.bDetectFriendlies = true;
    Hearing = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("Hearing"));
    Hearing->HearingRange = 2100.f;
    Hearing->DetectionByAffiliation = Sight->DetectionByAffiliation;
    Senses->ConfigureSense(*Sight);
    Senses->ConfigureSense(*Hearing);
    Senses->SetDominantSense(UAISense_Sight::StaticClass());
}

void ADHTrooperController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);
    Senses->OnTargetPerceptionUpdated.AddUniqueDynamic(this, &ADHTrooperController::Perceived);
    Routine = UDHTrooperTask::Build(this);
    RunBehaviorTree(Routine);
}

void ADHTrooperController::OnUnPossess()
{
    Senses->OnTargetPerceptionUpdated.RemoveDynamic(this, &ADHTrooperController::Perceived);
    Seen.Reset();
    Alert = FDHAlert();
    bNoise = false;
    Super::OnUnPossess();
}

void ADHTrooperController::Perceived(AActor* Actor, FAIStimulus Stimulus)
{
    ADHPlayerCharacter* Player = Cast<ADHPlayerCharacter>(Actor);
    if (!Player)
    {
        return;
    }
    if (Stimulus.Type == UAISense::GetSenseID<UAISense_Sight>())
    {
        if (Stimulus.WasSuccessfullySensed() && !Player->IsHidden())
        {
            Seen = Player;
        }
        else if (Seen.Get() == Player)
        {
            Seen.Reset();
        }
    }
    else if (Stimulus.Type == UAISense::GetSenseID<UAISense_Hearing>() && Stimulus.WasSuccessfullySensed())
    {
        LastKnown = Stimulus.StimulusLocation;
        bNoise = true;
    }
}

void ADHTrooperController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UBlackboardComponent* Board = GetBlackboardComponent();
    if (!GetPawn() || !Board)
    {
        return;
    }
    const bool bVisible = Seen.IsValid() && !Seen->IsHidden() && LineOfSightTo(Seen.Get());
    if (bVisible)
    {
        LastKnown = Seen->GetActorLocation();
    }
    if (bVisible || bNoise)
    {
        Board->SetValueAsVector(LastContact, LastKnown);
    }
    Alert.Update(DeltaSeconds, bVisible, bNoise, ConfirmDelay, SearchDuration);
    bNoise = false;
}

FName ADHTrooperController::GetAlertState() const
{
    switch (Alert.State)
    {
        case EDHAlert::Suspicious: return TEXT("Suspicious");
        case EDHAlert::Combat: return TEXT("Combat");
        case EDHAlert::Search: return TEXT("Search");
        default: return TEXT("Patrol");
    }
}

void ADHTrooperController::Act(float DeltaSeconds)
{
    if (ADHTrooper* Guard = Cast<ADHTrooper>(GetPawn()))
    {
        APawn* Target = Seen.Get();
        const bool bClear = Target && !Target->IsHidden() && LineOfSightTo(Target);
        Guard->Perform(Alert.State, GetBlackboardComponent()->GetValueAsVector(LastContact),
            bClear ? Target : nullptr, DeltaSeconds);
    }
}

UDHTrooperTask::UDHTrooperTask()
{
    bNotifyTick = true;
}

UBehaviorTree* UDHTrooperTask::Build(UObject* Outer)
{
    UBehaviorTree* Tree = NewObject<UBehaviorTree>(Outer);
    UBlackboardData* Data = NewObject<UBlackboardData>(Tree);
    Tree->BlackboardAsset = Data;
    FBlackboardEntry& Position = Data->Keys.AddDefaulted_GetRef();
    Position.EntryName = LastContact;
    Position.KeyType = NewObject<UBlackboardKeyType_Vector>(Data);

    UBTComposite_Selector* Selector = NewObject<UBTComposite_Selector>(Tree);
    Tree->RootNode = Selector;
    for (EDHAlert Mode : {EDHAlert::Combat, EDHAlert::Suspicious, EDHAlert::Search, EDHAlert::Patrol})
    {
        UDHTrooperTask* Task = NewObject<UDHTrooperTask>(Tree);
        Task->Branch = static_cast<uint8>(Mode);
        Selector->Children.AddDefaulted_GetRef().ChildTask = Task;
    }
    return Tree;
}

EBTNodeResult::Type UDHTrooperTask::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8*)
{
    const auto* AI = Cast<ADHTrooperController>(OwnerComp.GetAIOwner());
    return AI && static_cast<uint8>(AI->GetState()) == Branch ? EBTNodeResult::InProgress : EBTNodeResult::Failed;
}

void UDHTrooperTask::TickTask(UBehaviorTreeComponent& OwnerComp, uint8*, float DeltaSeconds)
{
    auto* AI = Cast<ADHTrooperController>(OwnerComp.GetAIOwner());
    if (!AI || static_cast<uint8>(AI->GetState()) != Branch)
    {
        FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
        return;
    }
    AI->Act(DeltaSeconds);
}
