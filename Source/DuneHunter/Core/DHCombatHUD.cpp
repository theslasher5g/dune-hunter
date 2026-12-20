#include "DHCombatHUD.h"
#include "../Components/HealthComponent.h"
#include "../Components/BountyComponent.h"
#include "../Components/InteractionComponent.h"
#include "../Interaction/DHBountyBoard.h"
#include "Engine/Engine.h"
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
        const auto* List = Pawn->FindComponentByClass<UBountyComponent>();
        if (List && List->IsOpen())
        {
            DrawBoard(*List);
            return;
        }
        const auto* Use = Pawn->FindComponentByClass<UInteractionComponent>();
        if (Use && Use->CanInteract())
        {
            DrawText(TEXT("[E / X]  Kopfgelder ansehen"), Accent, Margin, Y - Margin,
                GEngine->GetMediumFont());
        }
        DrawRect(Accent, (Canvas->SizeX - ReticleSize) / 2, (Canvas->SizeY - ReticleSize) / 2, ReticleSize, ReticleSize);
    }
}

void ADHCombatHUD::DrawBoard(const UBountyComponent& List)
{
    const auto* Board = List.GetBoard();
    const auto& Entries = List.GetEntries();
    const int32 First = List.PageStart();
    const int32 Last = FMath::Min(Entries.Num(), First + List.PageSize());
    const float Width = 620.f;
    const float Row = 78.f;
    const float Height = 154.f + Row * FMath::Max(1, Last - First);
    const float Scale = FMath::Min(Canvas->SizeX / (Width + 80.f), Canvas->SizeY / (Height + 90.f));
    const float S = FMath::Min(Scale, 1.65f);
    const float X = (Canvas->SizeX - Width * S) / 2;
    const float Y = (Canvas->SizeY - Height * S) / 2;
    const FLinearColor Paper(0.023f, 0.045f, 0.048f, 0.98f);
    const FLinearColor Gold(1.f, 0.67f, 0.26f);
    DrawRect(Paper, X, Y, Width*S, Height*S);
    DrawRect(Gold, X, Y, Width*S, 4*S);
    auto Label = [&](const FString& Text, float Left, float Top, float MaxWidth, float Size, FLinearColor Color)
    {
        float W = 0, H = 0;
        UFont* Font = GEngine->GetMediumFont();
        GetTextSize(Text, W, H, Font, 1.f);
        const float Fit = FMath::Min(Size, MaxWidth / FMath::Max(W, 1.f));
        DrawText(Text, Color, X + Left*S, Y + Top*S, Font, Fit*S);
    };
    Label(TEXT("KOPFGELDER"), 28, 22, 310, 1.65f, Gold);
    Label(Board->ResolveName(TEXT("Cantina")).ToString(), 396, 25, 200, 1.1f, Accent);
    if (Entries.IsEmpty())
    {
        Label(TEXT("Keine aktiven Gesuche"), 28, 90, 545, 1.1f, FLinearColor::White);
    }
    for (int32 I = First; I < Last; ++I)
    {
        const FDHBounty& Entry = Entries[I];
        const float Top = 79.f + (I - First)*Row;
        DrawRect(FLinearColor(0.14f, 0.22f, 0.21f), X+28*S, Y+(Top-10)*S, (Width-56)*S, S);
        Label(Entry.Alias.ToString(), 28, Top, 355, 1.3f, FLinearColor::White);
        Label(FString::Printf(TEXT("%d CR"), Entry.Reward), 396, Top, 195, 1.25f, Gold);
        const FString Detail = Board->ResolveName(Entry.Location).ToString() + TEXT("  /  ")
            + Board->ResolveName(Entry.Faction).ToString();
        Label(Detail, 28, Top + 30, 560, 1.f, Accent);
    }
    Label(List.HasNextPage() ? TEXT("[E / X]  Weiter") : TEXT("[E / X]  Schließen"),
        28, Height - 49, 550, 1.f, FLinearColor::White);
}
