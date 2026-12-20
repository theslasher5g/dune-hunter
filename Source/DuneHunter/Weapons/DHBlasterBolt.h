#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DHBlasterBolt.generated.h"

// Cosmetic only. The hit has already been resolved by the weapon.
UCLASS()
class DUNEHUNTER_API ADHBlasterBolt : public AActor
{
    GENERATED_BODY()

public:
    ADHBlasterBolt();
    void Launch(const FVector& Impact);
    virtual void Tick(float DeltaSeconds) override;

protected:
    UPROPERTY(EditDefaultsOnly, Category="Bolt")
    FVector TrailScale = FVector(0.65, 0.055, 0.055);

    UPROPERTY(EditDefaultsOnly, Category="Bolt")
    float LightRadius = 145.f;

    UPROPERTY(EditDefaultsOnly, Category="Bolt", meta=(ClampMin="1"))
    float Speed = 9000.f;

    UPROPERTY(EditDefaultsOnly, Category="Bolt", meta=(ClampMin="0.02"))
    float MinimumDuration = 0.07f;

    UPROPERTY(EditDefaultsOnly, Category="Bolt")
    FLinearColor Color = FLinearColor(0.1f, 0.8f, 1.f);

private:
    UPROPERTY(VisibleAnywhere, Category="Bolt")
    TObjectPtr<class UStaticMeshComponent> Trail;

    UPROPERTY(VisibleAnywhere, Category="Bolt")
    TObjectPtr<class UPointLightComponent> Glow;

    FVector Origin;
    FVector Target;
    float Elapsed = 0.f;
    float Duration = 0.f;
};
