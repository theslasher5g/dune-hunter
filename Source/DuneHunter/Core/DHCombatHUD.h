#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "DHCombatHUD.generated.h"

UCLASS()
class DUNEHUNTER_API ADHCombatHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;

private:
    void DrawBoard(const class UBountyComponent& List);

protected:
    UPROPERTY(EditDefaultsOnly, Category="Combat")
    FLinearColor Accent = FLinearColor(0.2f, 0.9f, 0.85f);

    UPROPERTY(EditDefaultsOnly, Category="Combat")
    FVector2D HealthBarSize = FVector2D(210, 12);

    UPROPERTY(EditDefaultsOnly, Category="Combat")
    float Margin = 32.f;

    UPROPERTY(EditDefaultsOnly, Category="Combat")
    float ReticleSize = 5.f;
};
