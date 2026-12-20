#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FDHHealthChanged, float, Remaining, float, Lost);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDHDeath);

UCLASS(ClassGroup=(DuneHunter), meta=(BlueprintSpawnableComponent))
class DUNEHUNTER_API UHealthComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintAssignable, Category="Health")
    FDHHealthChanged OnHealthChanged;

    UPROPERTY(BlueprintAssignable, Category="Health")
    FDHDeath OnDeath;

    UFUNCTION(BlueprintPure, Category="Health")
    float GetHealth() const { return Health; }

    UFUNCTION(BlueprintPure, Category="Health")
    float GetMaxHealth() const { return MaxHealth; }

    UFUNCTION(BlueprintPure, Category="Health")
    bool IsAlive() const { return Health > 0.f; }

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, Category="Health", meta=(ClampMin="1"))
    float MaxHealth = 100.f;

private:
    UPROPERTY(Transient)
    float Health = 0.f;

    UFUNCTION()
    void ReceiveDamage(AActor* Victim, float Amount, const UDamageType* Type,
        AController* InstigatorController, AActor* Source);
};
