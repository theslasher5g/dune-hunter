#pragma once

#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "WeaponComponent.generated.h"

UCLASS(ClassGroup=(DuneHunter), meta=(BlueprintSpawnableComponent))
class DUNEHUNTER_API UWeaponComponent : public UStaticMeshComponent
{
    GENERATED_BODY()

public:
    UWeaponComponent();

    UFUNCTION(BlueprintCallable, Category="Blaster")
    bool Fire(const FVector& ViewOrigin, const FVector& ViewDirection);

protected:
    UPROPERTY(EditDefaultsOnly, Category="Blaster", meta=(ClampMin="0"))
    float NoiseLoudness = 1.f;

    UPROPERTY(EditDefaultsOnly, Category="Blaster", meta=(ClampMin="1", Units="cm"))
    float Range = 12000.f;

    UPROPERTY(EditDefaultsOnly, Category="Blaster", meta=(ClampMin="0"))
    float Damage = 25.f;

    UPROPERTY(EditDefaultsOnly, Category="Blaster", meta=(ClampMin="0.01", Units="s"))
    float ShotInterval = 0.22f;

    UPROPERTY(EditDefaultsOnly, Category="Blaster", meta=(ClampMin="0", Units="cm"))
    float BarrelLength = 24.f;

    UPROPERTY(EditDefaultsOnly, Category="Blaster")
    TSubclassOf<class ADHBlasterBolt> BoltClass;

    UPROPERTY(EditDefaultsOnly, Category="Blaster")
    TSubclassOf<UDamageType> DamageType;

private:
    double NextShotTime = 0.0;
};
