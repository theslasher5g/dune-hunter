#include "DHPracticeTarget.h"
#include "../Components/HealthComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

ADHPracticeTarget::ADHPracticeTarget()
{
    Health = CreateDefaultSubobject<UHealthComponent>(TEXT("Health"));
    UStaticMeshComponent* Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
    SetRootComponent(Body);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Shape(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    Body->SetStaticMesh(Shape.Object);
    Body->SetCollisionProfileName(TEXT("BlockAll"));
}

float ADHPracticeTarget::TakeDamage(float Amount, const FDamageEvent& Event, AController* Shooter, AActor* Source)
{
    const float Applied = Super::TakeDamage(Amount, Event, Shooter, Source);
    if (!Health->IsAlive())
    {
        Destroy();
    }
    else if (Applied > 0.f && Shooter && Shooter->GetPawn())
    {
        UGameplayStatics::ApplyDamage(Shooter->GetPawn(), ReturnDamage, nullptr, this, nullptr);
    }
    return Applied;
}
