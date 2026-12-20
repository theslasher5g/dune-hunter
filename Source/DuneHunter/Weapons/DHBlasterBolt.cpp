#include "DHBlasterBolt.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

ADHBlasterBolt::ADHBlasterBolt()
{
    PrimaryActorTick.bCanEverTick = true;
    Trail = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Trail"));
    SetRootComponent(Trail);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Shape(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    Trail->SetStaticMesh(Shape.Object);
    Trail->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Trail->SetCastShadow(false);
    Glow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Glow"));
    Glow->SetupAttachment(Trail);
    Glow->SetCastShadows(false);
}

void ADHBlasterBolt::Launch(const FVector& Impact)
{
    Origin = GetActorLocation();
    Trail->SetWorldScale3D(TrailScale);
    Glow->SetAttenuationRadius(LightRadius);
    Target = Impact;
    Duration = FMath::Max(MinimumDuration, float(FVector::Distance(Origin, Target)) / Speed);
    Trail->SetVectorParameterValueOnMaterials(TEXT("Color"), FVector(Color.R, Color.G, Color.B));
    Glow->SetLightColor(Color);
}

void ADHBlasterBolt::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Elapsed += DeltaSeconds;
    if (Elapsed >= Duration)
    {
        Destroy();
        return;
    }
    SetActorLocation(FMath::Lerp(Origin, Target, Elapsed / Duration));
}
