#include "DHCombatHUD.h"
#include "../Components/HealthComponent.h"
#include "Engine/Canvas.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"

void ADHCombatHUD::DrawHUD()
{
    Super::DrawHUD();
    const APawn* Pawn = GetOwningPlayerController() ? GetOwningPlayerController()->GetPawn() : nullptr;
    const UHealthComponent* Health = Pawn ? Pawn->FindComponentByClass<UHealthComponent>() : nullptr;
    if (!Canvas || !Health)
    {
        return;
    }
    const float Y = Canvas->SizeY - Margin - HealthBarSize.Y;
    DrawRect(FLinearColor::Black, Margin, Y, HealthBarSize.X, HealthBarSize.Y);
    DrawRect(Accent, Margin, Y, HealthBarSize.X * Health->GetHealth() / Health->GetMaxHealth(), HealthBarSize.Y);
    if (Health->IsAlive())
    {
        DrawRect(Accent, (Canvas->SizeX - ReticleSize) / 2, (Canvas->SizeY - ReticleSize) / 2, ReticleSize, ReticleSize);
    }
}
