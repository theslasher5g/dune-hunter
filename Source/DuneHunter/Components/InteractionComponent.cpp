#include "InteractionComponent.h"
#include "BountyComponent.h"
#include "HealthComponent.h"
#include "../Interaction/DHBountyBoard.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"

UInteractionComponent::UInteractionComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickInterval = 0.1f;
}

void UInteractionComponent::Refresh()
{
    Focus.Reset();
    const APawn* Pawn = Cast<APawn>(GetOwner());
    const auto* Health = GetOwner()->FindComponentByClass<UHealthComponent>();
    if (!Pawn || !Pawn->IsLocallyControlled() || (Health && !Health->IsAlive()))
    {
        return;
    }
    const FVector Start = Pawn->GetPawnViewLocation();
    const FVector Facing = Pawn->GetControlRotation().Vector().GetSafeNormal2D();
    double Nearest = Reach;
    for (TActorIterator<ADHBountyBoard> It(GetWorld()); It; ++It)
    {
        const FVector ToBoard = It->GetActorLocation() - Start;
        if (ToBoard.Size() > Nearest || FVector::DotProduct(Facing, ToBoard.GetSafeNormal2D()) < MinimumFacing)
        {
            continue;
        }
        FCollisionQueryParams Query(SCENE_QUERY_STAT(BoardSight), false, Pawn);
        Query.AddIgnoredActor(*It);
        if (!GetWorld()->LineTraceTestByChannel(Start, It->GetActorLocation(), ECC_Visibility, Query))
        {
            Nearest = ToBoard.Size();
            Focus = *It;
        }
    }
}

void UInteractionComponent::Interact()
{
    Refresh();
    if (auto* List = GetOwner()->FindComponentByClass<UBountyComponent>())
    {
        if (List->IsOpen() && List->GetBoard() == Focus.Get())
        {
            List->Advance();
        }
        else
        {
            List->Open(Focus.Get());
        }
    }
}

void UInteractionComponent::TickComponent(float Delta, ELevelTick TickType, FActorComponentTickFunction* TickFunction)
{
    Super::TickComponent(Delta, TickType, TickFunction);
    Refresh();
    if (auto* List = GetOwner()->FindComponentByClass<UBountyComponent>())
    {
        if (List->IsOpen() && List->GetBoard() != Focus.Get())
        {
            List->Close();
        }
    }
}
