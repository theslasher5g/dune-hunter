#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "BehaviorTree/BTTaskNode.h"
#include "Perception/AIPerceptionTypes.h"
#include "DHAlert.h"
#include "DHTrooperController.generated.h"

UCLASS()
class DUNEHUNTER_API ADHTrooperController : public AAIController
{
    GENERATED_BODY()

public:
    ADHTrooperController();
    virtual void Tick(float DeltaSeconds) override;
    virtual void OnPossess(APawn* InPawn) override;
    virtual void OnUnPossess() override;

    UFUNCTION(BlueprintPure, Category="Guard")
    FName GetAlertState() const;

    EDHAlert GetState() const { return Alert.State; }
    void Act(float DeltaSeconds);

protected:
    UPROPERTY(VisibleAnywhere, Category="Guard")
    TObjectPtr<class UAIPerceptionComponent> Senses;

    UPROPERTY(VisibleAnywhere, Category="Guard")
    TObjectPtr<class UAISenseConfig_Sight> Sight;

    UPROPERTY(VisibleAnywhere, Category="Guard")
    TObjectPtr<class UAISenseConfig_Hearing> Hearing;

    UPROPERTY(EditDefaultsOnly, Category="Guard", meta=(ClampMin="0.01"))
    float ConfirmDelay = 1.2f;

    UPROPERTY(EditDefaultsOnly, Category="Guard", meta=(ClampMin="0.1"))
    float SearchDuration = 5.f;

private:
    UFUNCTION()
    void Perceived(AActor* Actor, FAIStimulus Stimulus);

    UPROPERTY(Transient)
    TObjectPtr<UBehaviorTree> Routine;

    FDHAlert Alert;
    TWeakObjectPtr<APawn> Seen;
    bool bNoise = false;
    FVector LastKnown = FVector::ZeroVector;
};

UCLASS()
class DUNEHUNTER_API UDHTrooperTask : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UDHTrooperTask();
    static UBehaviorTree* Build(UObject* Outer);
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* Memory) override;
    virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* Memory, float DeltaSeconds) override;

private:
    // Reflected so the behavior tree manager copies the selector branch into each template.
    UPROPERTY()
    uint8 Branch = 0;
};
