#include "DHBountyBoard.h"
#include "../Core/DHSettlement.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

ADHBountyBoard::ADHBountyBoard()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    auto* Frame = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Frame"));
    SetRootComponent(Frame);
    Frame->SetStaticMesh(Cube.Object);
    Frame->SetCollisionProfileName(TEXT("BlockAll"));
    // Keep the root at unit scale so the text stays legible.
    auto* Panel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Panel"));
    Panel->SetupAttachment(Frame);
    Panel->SetStaticMesh(Cube.Object);
    Panel->SetRelativeScale3D(FVector(0.24, 3.4, 1.95));
    Panel->SetRelativeLocation(FVector(38, 0, 0));
    Panel->SetCollisionProfileName(TEXT("BlockAll"));
    auto* Sign = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Heading"));
    Sign->SetupAttachment(Frame);
    Sign->SetRelativeLocation(FVector(52, 0, 0));
    Sign->SetHorizontalAlignment(EHTA_Center);
    Sign->SetVerticalAlignment(EVRTA_TextCenter);
    Sign->SetTextRenderColor(FColor(32, 63, 68));
    Sign->SetWorldSize(40.f);
    Sign->SetText(NSLOCTEXT("DuneHunter", "BoardSign", "KOPFGELDER"));
}

FText ADHBountyBoard::ResolveName(FName Key) const
{
    const FDHNameRow* Row = Names ? Names->FindRow<FDHNameRow>(Key, TEXT("Board"), false) : nullptr;
    return Row ? Row->DisplayName : FText::FromName(Key);
}
