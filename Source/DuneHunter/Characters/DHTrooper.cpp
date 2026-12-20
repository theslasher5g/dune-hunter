#include "DHTrooper.h"
#include "../AI/DHCoverGenerator.h"
#include "../AI/DHTrooperController.h"
#include "../Components/HealthComponent.h"
#include "../Components/WeaponComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SplineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EnvironmentQuery/EnvQuery.h"
#include "EnvironmentQuery/EnvQueryManager.h"
#include "EnvironmentQuery/EnvQueryOption.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UObject/ConstructorHelpers.h"

ADHTrooper::ADHTrooper()
{
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    AIControllerClass = ADHTrooperController::StaticClass();
    bUseControllerRotationYaw = false;
    GetCapsuleComponent()->InitCapsuleSize(36.f, 94.f);
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
    Health = CreateDefaultSubobject<UHealthComponent>(TEXT("Health"));
    Rifle = CreateDefaultSubobject<UWeaponComponent>(TEXT("Rifle"));
    Rifle->SetupAttachment(GetRootComponent());
    Rifle->SetRelativeLocation(FVector(42, 22, 26));
    CoverRadii = {240.f, 480.f, 680.f};

    // Original blockout: split lenses, flared shoulders and an ochre left pauldron.
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    auto Armor = [this](FName Name, FVector At, FVector Size, bool bAccent = false)
    {
        auto* Plate = CreateDefaultSubobject<UStaticMeshComponent>(Name);
        Plate->SetupAttachment(GetRootComponent());
        Plate->SetStaticMesh(Cube.Object);
        Plate->SetRelativeLocation(At);
        Plate->SetRelativeScale3D(Size / 100.0);
        Plate->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Plate->SetCanEverAffectNavigation(false);
        Plate->ComponentTags.Add(bAccent ? TEXT("Trim") : TEXT("Armor"));
    };
    Armor(TEXT("Torso"), {0, 0, 15}, {38, 49, 68});
    Armor(TEXT("Breastplate"), {19, 0, 30}, {9, 55, 34});
    Armor(TEXT("Helmet"), {0, 0, 69}, {33, 35, 37});
    Armor(TEXT("Brow"), {5, 0, 85}, {41, 43, 7});
    Armor(TEXT("LensL"), {18, -9, 72}, {6, 10, 8}, true);
    Armor(TEXT("LensR"), {18, 9, 72}, {6, 10, 8}, true);
    Armor(TEXT("Pauldron"), {0, -32, 37}, {32, 18, 24}, true);
    Armor(TEXT("ArmL"), {2, -32, 12}, {19, 16, 45});
    Armor(TEXT("ArmR"), {1, 32, 24}, {20, 16, 47});
    Armor(TEXT("LegL"), {3, -14, -54}, {24, 21, 78});
    Armor(TEXT("LegR"), {-3, 14, -54}, {24, 21, 78});
}

void ADHTrooper::BeginPlay()
{
    Super::BeginPlay();
    Health->OnDeath.AddDynamic(this, &ADHTrooper::Die);
    TInlineComponentArray<UStaticMeshComponent*> Parts(this);
    for (UStaticMeshComponent* Part : Parts)
    {
        const FLinearColor Tint = Part->ComponentHasTag(TEXT("Trim")) ? TrimColor : ArmorColor;
        Part->SetVectorParameterValueOnMaterials(TEXT("Color"), FVector(Tint.R, Tint.G, Tint.B));
    }
    CoverQuery = NewObject<UEnvQuery>(this);
    UEnvQueryOption* Option = NewObject<UEnvQueryOption>(CoverQuery);
    Option->Generator = NewObject<UDHCoverGenerator>(Option);
    CoverQuery->GetOptionsMutable().Add(Option);
}

void ADHTrooper::Die()
{
    SetActorEnableCollision(false);
    DetachFromControllerPendingDestroy();
    Destroy();
}

bool ADHTrooper::IsCover(const FVector& Candidate) const
{
    const FCollisionQueryParams Params(SCENE_QUERY_STAT(DHCover), false, this);
    const UCapsuleComponent* Capsule = GetCapsuleComponent();
    const FCollisionShape Shape = FCollisionShape::MakeCapsule(Capsule->GetScaledCapsuleRadius(),
        Capsule->GetScaledCapsuleHalfHeight() - 1.f);
    // Static walls must shield the chest. Reject destinations behind impassable geometry.
    return GetWorld()->LineTraceTestByObjectType(Candidate, ThreatPoint, FCollisionObjectQueryParams(ECC_WorldStatic), Params)
        && !GetWorld()->SweepTestByChannel(GetActorLocation(), Candidate, FQuat::Identity, ECC_Pawn, Shape, Params);
}

void ADHTrooper::FindCover(const FVector& Threat)
{
    UEnvQueryManager* Manager = UEnvQueryManager::GetCurrent(GetWorld());
    if (!Manager || !CoverQuery)
    {
        return;
    }
    ThreatPoint = Threat;
    // The engine runs this small query only after a burst, never every frame.
    const auto Result = Manager->RunInstantQuery(FEnvQueryRequest(CoverQuery, this), EEnvQueryRunMode::AllMatching);
    if (!Result.IsValid() || !Result->IsSuccessful())
    {
        return;
    }
    double Best = TNumericLimits<double>::Max();
    FiringPoint = GetActorLocation();
    for (int32 Index = 0; Index < Result->Items.Num(); ++Index)
    {
        const FVector Point = Result->GetItemAsLocation(Index);
        const double Distance = FVector::DistSquared(Point, FiringPoint);
        if (Distance < Best)
        {
            Best = Distance;
            CoverPoint = Point;
            Phase = ECoverPhase::Moving;
            PhaseTime = 0.f;
        }
    }
}

bool ADHTrooper::MoveToward(const FVector& Destination)
{
    const FVector Delta = Destination - GetActorLocation();
    if (Delta.Size2D() <= Arrival)
    {
        return true;
    }
    AddMovementInput(Delta.GetSafeNormal2D());
    return false;
}

bool ADHTrooper::FollowCover(float DeltaSeconds)
{
    if (Phase == ECoverPhase::None)
    {
        return false;
    }
    PhaseTime += DeltaSeconds;
    GetCharacterMovement()->MaxWalkSpeed = RunSpeed;
    if (Phase == ECoverPhase::Moving && (PhaseTime >= MoveTimeout || MoveToward(CoverPoint)))
    {
        Phase = PhaseTime >= MoveTimeout ? ECoverPhase::Returning : ECoverPhase::Hidden;
        PhaseTime = 0.f;
    }
    else if (Phase == ECoverPhase::Hidden && PhaseTime >= HideSeconds)
    {
        Phase = ECoverPhase::Returning;
        PhaseTime = 0.f;
    }
    else if (Phase == ECoverPhase::Returning && (PhaseTime >= MoveTimeout || MoveToward(FiringPoint)))
    {
        Phase = ECoverPhase::None;
    }
    return true;
}

void ADHTrooper::TurnTo(const FVector& Direction, float DeltaSeconds)
{
    SetActorRotation(FMath::RInterpTo(GetActorRotation(), FRotator(0, Direction.Rotation().Yaw, 0),
        DeltaSeconds, TurnSpeed));
}

void ADHTrooper::Perform(EDHAlert Mode, const FVector& Contact, APawn* Target, float DeltaSeconds)
{
    Cooldown -= DeltaSeconds;
    if (!Health->IsAlive() || FollowCover(DeltaSeconds))
    {
        return;
    }
    if (Mode != EDHAlert::Search)
    {
        SearchTime = 0.f;
    }
    if (Mode == EDHAlert::Patrol)
    {
        Shots = 0;
        if (Route && Route->GetNumberOfSplinePoints() >= 2)
        {
            GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
            const FVector Goal = Route->GetLocationAtSplinePoint(Waypoint, ESplineCoordinateSpace::World);
            TurnTo(Goal - GetActorLocation(), DeltaSeconds);
            if (MoveToward(Goal))
            {
                Waypoint = (Waypoint + 1) % Route->GetNumberOfSplinePoints();
            }
        }
        return;
    }
    FVector Direction = Contact - GetActorLocation();
    if (Mode == EDHAlert::Search)
    {
        SearchTime += DeltaSeconds;
        Direction = Direction.RotateAngleAxis(SearchArc * FMath::Sin(SearchTime), FVector::UpVector);
    }
    TurnTo(Direction, DeltaSeconds);
    if (Mode != EDHAlert::Combat || !Target || Cooldown > 0.f)
    {
        return;
    }

    const FVector Origin = GetPawnViewLocation();
    const FVector Aim = (Target->GetActorLocation() - Origin).GetSafeNormal();
    if (Rifle->Fire(Origin, FMath::VRandCone(Aim, FMath::DegreesToRadians(SpreadDegrees))))
    {
        Cooldown = FireInterval;
        if (++Shots >= ShotsBeforeCover)
        {
            Shots = 0;
            FindCover(Contact);
        }
    }
}
