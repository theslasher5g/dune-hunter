#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "../Bounty/DHBounty.h"
#include "BountyComponent.generated.h"

UCLASS(ClassGroup=(DuneHunter), meta=(BlueprintSpawnableComponent))
class DUNEHUNTER_API UBountyComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    void Open(class ADHBountyBoard* Source);
    void Close();
    void Advance();

    UFUNCTION(BlueprintPure, Category="Bounty")
    bool IsOpen() const { return Board.IsValid(); }

    UFUNCTION(BlueprintPure, Category="Bounty")
    int32 GetEntryCount() const { return Entries.Num(); }

    int32 PageSize() const { return EntriesPerPage; }
    int32 PageStart() const { return FirstIndex; }
    bool HasNextPage() const { return FirstIndex + EntriesPerPage < Entries.Num(); }
    const TArray<FDHBounty>& GetEntries() const { return Entries; }
    const ADHBountyBoard* GetBoard() const;

protected:
    UPROPERTY(EditDefaultsOnly, Category="Bounty", meta=(ClampMin="1", ClampMax="5"))
    int32 EntriesPerPage = 3;

private:
    TWeakObjectPtr<ADHBountyBoard> Board;
    TArray<FDHBounty> Entries;
    int32 FirstIndex = 0;
};
