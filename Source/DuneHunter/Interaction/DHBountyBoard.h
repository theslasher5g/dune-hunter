#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DHBountyBoard.generated.h"

UCLASS()
class DUNEHUNTER_API ADHBountyBoard : public AActor
{
    GENERATED_BODY()

public:
    ADHBountyBoard();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Board", meta=(RequiredAssetDataTags="RowStructure=/Script/DuneHunter.DHBounty"))
    TObjectPtr<class UDataTable> Bounties;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Board", meta=(RequiredAssetDataTags="RowStructure=/Script/DuneHunter.DHNameRow"))
    TObjectPtr<UDataTable> Names;

    FText ResolveName(FName Key) const;
};
