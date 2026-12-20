#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractionComponent.generated.h"

UCLASS(ClassGroup=(DuneHunter), meta=(BlueprintSpawnableComponent))
class DUNEHUNTER_API UInteractionComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UInteractionComponent();

    UFUNCTION(BlueprintCallable, Category="Interaction")
    void Interact();

    UFUNCTION(BlueprintPure, Category="Interaction")
    bool CanInteract() const { return Focus.IsValid(); }

    virtual void TickComponent(float Delta, ELevelTick TickType, FActorComponentTickFunction* TickFunction) override;

protected:
    UPROPERTY(EditDefaultsOnly, Category="Interaction", meta=(ClampMin="1"))
    float Reach = 350.f;

    UPROPERTY(EditDefaultsOnly, Category="Interaction", meta=(ClampMin="-1", ClampMax="1"))
    float MinimumFacing = 0.45f;

private:
    TWeakObjectPtr<class ADHBountyBoard> Focus;
    void Refresh();
};
