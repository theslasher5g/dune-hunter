#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DHCivilian.generated.h"

class UBlackboardComponent;
class USplineComponent;
class UStaticMeshComponent;
enum class EDHCivilianAction : uint8;

UCLASS()
class DUNEHUNTER_API ADHCivilian : public ACharacter
{
    GENERATED_BODY()

public:
    ADHCivilian();
    float SpawnHeight(bool bChair) const;
    void AssignRoute(USplineComponent* InRoute, bool bChair);
    EDHCivilianAction ChooseAction() const;
    void PerformAction(EDHCivilianAction Action, UBlackboardComponent& Board, float DeltaSeconds);
    virtual void Tick(float DeltaSeconds) override;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, Category="Routine", meta=(ClampMin="1"))
    float WalkSpeed = 145.f;

    UPROPERTY(EditDefaultsOnly, Category="Routine", meta=(ClampMin="1"))
    float ArrivalRadius = 38.f;

    UPROPERTY(EditDefaultsOnly, Category="Routine", meta=(ClampMin="1"))
    float LookRadius = 300.f;

    UPROPERTY(EditDefaultsOnly, Category="Routine", meta=(ClampMin="1"))
    float AvoidRadius = 155.f;

    UPROPERTY(EditDefaultsOnly, Category="Routine", meta=(ClampMin="0.01"))
    float LookDuration = 1.6f;

    UPROPERTY(EditDefaultsOnly, Category="Routine", meta=(ClampMin="0.01"))
    float TurnSpeed = 6.f;

    UPROPERTY(EditDefaultsOnly, Category="Routine", meta=(ClampMin="1"))
    float SeatHeight = 44.f;

    UPROPERTY(EditDefaultsOnly, Category="Appearance", meta=(ClampMin="1"))
    float StrideLength = 135.f;

    UPROPERTY(EditDefaultsOnly, Category="Appearance")
    float SwingDegrees = 24.f;

    UPROPERTY(EditDefaultsOnly, Category="Appearance")
    TArray<FLinearColor> CoatColors;

private:
    UPROPERTY(Transient)
    TObjectPtr<USplineComponent> Route;

    UPROPERTY(Transient)
    TObjectPtr<class UBehaviorTree> Routine;

    UPROPERTY()
    TObjectPtr<USceneComponent> UpperBody;

    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Coat;

    UPROPERTY()
    TArray<TObjectPtr<USceneComponent>> Hips;

    UPROPERTY()
    TArray<TObjectPtr<USceneComponent>> Shoulders;

    bool bSeated = false;
    float LookTime = 0.f;
    float WalkPhase = 0.f;
    float AttentionYaw = 0.f;
    void Face(const FVector& Direction, float DeltaSeconds);
    bool CanStep(const FVector& Direction) const;
};
