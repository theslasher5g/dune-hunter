#include "HealthComponent.h"
#include "GameFramework/Actor.h"

void UHealthComponent::BeginPlay()
{
    Super::BeginPlay();
    Health = MaxHealth;
    GetOwner()->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::ReceiveDamage);
}

void UHealthComponent::ReceiveDamage(AActor*, float Amount, const UDamageType*, AController*, AActor*)
{
    if (!IsAlive() || Amount <= 0.f || !FMath::IsFinite(Amount))
    {
        return;
    }

    const float Lost = FMath::Min(Health, Amount);
    Health -= Lost;
    const bool bFatal = !IsAlive();
    OnHealthChanged.Broadcast(Health, Lost);
    if (bFatal)
    {
        OnDeath.Broadcast();
    }
}
