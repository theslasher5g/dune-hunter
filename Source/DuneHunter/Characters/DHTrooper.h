#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Components/SplineComponent.h"
#include "../AI/DHAlert.h"
#include "DHTrooper.generated.h"

UCLASS()
class DUNEHUNTER_API ADHTrooper : public ACharacter
{
    GENERATED_BODY()

public:
    ADHTrooper();
    void AssignPath(class USplineComponent* InPath) { Route = InPath; }
    void Perform(EDHAlert Mode, const FVector& Contact, APawn* Target, float DeltaSeconds);
    bool IsCover(const FVector& Candidate) const;

    UPROPERTY(EditDefaultsOnly, Category="Cover", meta=(ClampMin="4", ClampMax="32"))
    int32 CoverSamples = 12;

    UPROPERTY(EditDefaultsOnly, Category="Cover")
    TArray<float> CoverRadii;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Guard")
    TObjectPtr<class UHealthComponent> Health;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Guard")
    TObjectPtr<class UWeaponComponent> Rifle;

    UPROPERTY(EditDefaultsOnly, Category="Guard")
    float PatrolSpeed = 175.f;

    UPROPERTY(EditDefaultsOnly, Category="Guard")
    float RunSpeed = 380.f;

    UPROPERTY(EditDefaultsOnly, Category="Guard", meta=(ClampMin="1"))
    float Arrival = 35.f;

    UPROPERTY(EditDefaultsOnly, Category="Guard")
    float TurnSpeed = 7.f;

    UPROPERTY(EditDefaultsOnly, Category="Guard")
    float SearchArc = 55.f;

    UPROPERTY(EditDefaultsOnly, Category="Guard", meta=(ClampMin="0.1"))
    float FireInterval = 1.15f;

    UPROPERTY(EditDefaultsOnly, Category="Guard", meta=(ClampMin="0", ClampMax="45"))
    float SpreadDegrees = 2.5f;

    UPROPERTY(EditDefaultsOnly, Category="Cover", meta=(ClampMin="1"))
    int32 ShotsBeforeCover = 3;

    UPROPERTY(EditDefaultsOnly, Category="Cover", meta=(ClampMin="0"))
    float HideSeconds = 1.5f;

    UPROPERTY(EditDefaultsOnly, Category="Cover", meta=(ClampMin="0.1"))
    float MoveTimeout = 2.5f;

    UPROPERTY(EditDefaultsOnly, Category="Guard")
    FLinearColor ArmorColor = FLinearColor(0.08f, 0.16f, 0.13f);

    UPROPERTY(EditDefaultsOnly, Category="Guard")
    FLinearColor TrimColor = FLinearColor(0.99f, 0.49f, 0.06f);

private:
    UPROPERTY(Transient)
    TObjectPtr<USplineComponent> Route;

    UPROPERTY(Transient)
    TObjectPtr<class UEnvQuery> CoverQuery;

    UFUNCTION()
    void Die();

    void FindCover(const FVector& Threat);
    bool FollowCover(float DeltaSeconds);
    void TurnTo(const FVector& Direction, float DeltaSeconds);
    bool MoveToward(const FVector& Destination);

    enum class ECoverPhase : uint8 { None, Moving, Hidden, Returning };
    ECoverPhase Phase = ECoverPhase::None;
    FVector ThreatPoint = FVector::ZeroVector;
    FVector CoverPoint = FVector::ZeroVector;
    FVector FiringPoint = FVector::ZeroVector;
    int32 Waypoint = 1;
    int32 Shots = 0;
    float PhaseTime = 0.f;
    float Cooldown = 0.f;
    float SearchTime = 0.f;
};
