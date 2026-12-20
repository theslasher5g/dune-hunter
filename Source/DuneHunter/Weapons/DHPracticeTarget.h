#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DHPracticeTarget.generated.h"

UCLASS()
class DUNEHUNTER_API ADHPracticeTarget : public AActor
{
    GENERATED_BODY()

public:
    ADHPracticeTarget();
    virtual float TakeDamage(float Amount, const FDamageEvent& Event, AController* Shooter, AActor* Source) override;

protected:
    UPROPERTY(VisibleAnywhere, Category="Practice")
    TObjectPtr<class UHealthComponent> Health;

    UPROPERTY(EditDefaultsOnly, Category="Practice")
    float ReturnDamage = 35.f;
};
