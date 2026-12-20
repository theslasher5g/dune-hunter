#include "BountyComponent.h"
#include "../Interaction/DHBountyBoard.h"

const ADHBountyBoard* UBountyComponent::GetBoard() const
{
    return Board.Get();
}

void UBountyComponent::Open(ADHBountyBoard* Source)
{
    Close();
    if (!IsValid(Source) || !Source->Bounties || Source->Bounties->GetRowStruct() != FDHBounty::StaticStruct())
    {
        return;
    }
    Board = Source;
    TArray<FName> Keys = Source->Bounties->GetRowNames();
    Keys.Sort(FNameLexicalLess());
    for (const FName Key : Keys)
    {
        if (const auto* Entry = Source->Bounties->FindRow<FDHBounty>(Key, TEXT("BountyList")))
        {
            Entries.Add(*Entry);
        }
    }
}

void UBountyComponent::Advance()
{
    if (HasNextPage())
    {
        FirstIndex += EntriesPerPage;
    }
    else
    {
        Close();
    }
}

void UBountyComponent::Close()
{
    FirstIndex = 0;
    Board.Reset();
    Entries.Reset();
}
