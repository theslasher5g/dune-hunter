#include "DHCivilian.h"
#include "../AI/DHCivilianTask.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SplineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "CollisionShape.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    constexpr float StandingHalfHeight = 90.f;
    constexpr float SeatedHalfHeight = 58.f;
    constexpr float BodyRadius = 32.f;
    constexpr float HipHeight = 84.f;
    constexpr float ThighLength = 40.f;
    constexpr float Clearance = 2.f;
}

ADHCivilian::ADHCivilian()
{
    PrimaryActorTick.bCanEverTick = true;
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    AIControllerClass = AAIController::StaticClass();
    bUseControllerRotationYaw = false;
    GetCapsuleComponent()->InitCapsuleSize(BodyRadius, StandingHalfHeight);
    GetCharacterMovement()->bOrientRotationToMovement = false;
    CoatColors = {FLinearColor(0.07f, 0.24f, 0.29f), FLinearColor(0.71f, 0.28f, 0.11f),
                  FLinearColor(0.55f, 0.45f, 0.19f)};

    // Local dimensions are in centimetres, relative to hip and shoulder pivots.
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Box(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Ball(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    auto Pivot = [this](FName Name, USceneComponent* Parent, FVector At)
    {
        USceneComponent* Joint = CreateDefaultSubobject<USceneComponent>(Name);
        Joint->SetupAttachment(Parent);
        Joint->SetRelativeLocation(At);
        return Joint;
    };
    auto Part = [this](FName Name, USceneComponent* Parent, FVector At, FVector Size, bool bRound = false)
    {
        UStaticMeshComponent* Piece = CreateDefaultSubobject<UStaticMeshComponent>(Name);
        Piece->SetupAttachment(Parent);
        Piece->SetStaticMesh(bRound ? Ball.Object : Box.Object);
        Piece->SetRelativeLocation(At);
        Piece->SetRelativeScale3D(Size / 100.0);
        Piece->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Piece->SetCanEverAffectNavigation(false);
        return Piece;
    };

    const float HipZ = HipHeight - StandingHalfHeight;
    UpperBody = Pivot(TEXT("Torso"), GetRootComponent(), FVector(0, 0, HipZ));
    Coat = Part(TEXT("Coat"), UpperBody, FVector(0, 0, 28), FVector(34, 46, 68));
    Part(TEXT("Head"), UpperBody, FVector(0, 0, 78), FVector(29, 30, 36), true);
    Part(TEXT("Brim"), UpperBody, FVector(1, 0, 88), FVector(51, 51, 6), true);
    Part(TEXT("Mask"), UpperBody, FVector(13, 0, 78), FVector(9, 25, 10), true);
    for (int32 Side : {-1, 1})
    {
        const FString Suffix = Side < 0 ? TEXT("L") : TEXT("R");
        auto Name = [&](const TCHAR* Base) { return FName(*(FString(Base) + Suffix)); };
        USceneComponent* Hip = Pivot(Name(TEXT("Hip")), GetRootComponent(), FVector(0, Side*12, HipZ));
        Hips.Add(Hip);
        Part(Name(TEXT("Thigh")), Hip, FVector(0, 0, -20), FVector(19, 17, ThighLength));
        USceneComponent* Knee = Pivot(Name(TEXT("Knee")), Hip, FVector(0, 0, -ThighLength));
        Part(Name(TEXT("Shin")), Knee, FVector(0, 0, -20), FVector(15, 15, 40));
        Part(Name(TEXT("Boot")), Knee, FVector(6, 0, -39), FVector(29, 17, 10));

        USceneComponent* Shoulder = Pivot(Name(TEXT("Shoulder")), UpperBody, FVector(0, Side*29, 53));
        Shoulders.Add(Shoulder);
        Part(Name(TEXT("Sleeve")), Shoulder, FVector(1, 0, -23), FVector(15, 13, 54));
        Part(Name(TEXT("Glove")), Shoulder, FVector(3, 0, -54), FVector(13, 12, 16), true);
    }
}

float ADHCivilian::SpawnHeight(bool bChair) const
{
    return (bChair ? SeatHeight + SeatedHalfHeight : StandingHalfHeight) + Clearance;
}

void ADHCivilian::AssignRoute(USplineComponent* InRoute, bool bChair)
{
    Route = InRoute;
    bSeated = bChair;
}

void ADHCivilian::BeginPlay()
{
    Super::BeginPlay();
    if (!Route)
    {
        return;
    }
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    if (bSeated)
    {
        GetCharacterMovement()->DisableMovement();
        GetCapsuleComponent()->SetCapsuleHalfHeight(SeatedHalfHeight);
        const FVector Offset(0, 0, -SeatedHalfHeight);
        UpperBody->SetRelativeLocation(Offset);
        for (USceneComponent* Hip : Hips)
        {
            Hip->SetRelativeLocation(FVector(0, Hip->GetRelativeLocation().Y, Offset.Z));
            Hip->SetRelativeRotation(FRotator(90, 0, 0));
            // Counter-rotate the knee to keep the lower legs vertical.
            for (USceneComponent* Child : Hip->GetAttachChildren())
            {
                if (!Child->IsA<UStaticMeshComponent>())
                {
                    Child->SetRelativeRotation(FRotator(-90, 0, 0));
                }
            }
        }
        for (USceneComponent* Shoulder : Shoulders)
        {
            Shoulder->SetRelativeRotation(FRotator(35, 0, 0));
        }
    }
    if (!CoatColors.IsEmpty())
    {
        const int32 Index = GetTypeHash(GetActorLocation()) % CoatColors.Num();
        const FLinearColor Tint = CoatColors[Index];
        Coat->SetVectorParameterValueOnMaterials(TEXT("Color"), FVector(Tint.R, Tint.G, Tint.B));
    }
    if (AAIController* AI = Cast<AAIController>(GetController()))
    {
        Routine = UDHCivilianTask::BuildTree(this);
        if (AI->RunBehaviorTree(Routine))
        {
            AI->GetBlackboardComponent()->SetValueAsInt(UDHCivilianTask::WaypointKey, bSeated ? 0 : 1);
        }
    }
}

EDHCivilianAction ADHCivilian::ChooseAction() const
{
    const APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    if (Player && !Player->IsHidden())
    {
        const float Distance = GetHorizontalDistanceTo(Player);
        if (Distance < LookRadius && (bSeated || Distance < AvoidRadius || LookTime < LookDuration))
        {
            FCollisionQueryParams Query(SCENE_QUERY_STAT(CivilianLook), false, this);
            Query.AddIgnoredActor(Player);
            if (!GetWorld()->LineTraceTestByChannel(GetPawnViewLocation(), Player->GetPawnViewLocation(),
                ECC_Visibility, Query))
            {
                return EDHCivilianAction::React;
            }
        }
    }
    return bSeated ? EDHCivilianAction::Sit : EDHCivilianAction::Walk;
}

void ADHCivilian::Face(const FVector& Direction, float DeltaSeconds)
{
    const FRotator Target(0, Direction.Rotation().Yaw, 0);
    if (bSeated)
    {
        constexpr float MaxTwist = 70.f;
        AttentionYaw = FMath::ClampAngle(float(Target.Yaw - GetActorRotation().Yaw), -MaxTwist, MaxTwist);
    }
    else
    {
        SetActorRotation(FMath::RInterpTo(GetActorRotation(), Target, DeltaSeconds, TurnSpeed));
    }
}

bool ADHCivilian::CanStep(const FVector& Direction) const
{
    const FVector Start = GetActorLocation();
    const FCollisionShape Body = FCollisionShape::MakeCapsule(BodyRadius, StandingHalfHeight - Clearance);
    return !GetWorld()->SweepTestByChannel(Start, Start + Direction * AvoidRadius, FQuat::Identity,
        ECC_Pawn, Body, FCollisionQueryParams(SCENE_QUERY_STAT(CivilianStep), false, this));
}

void ADHCivilian::PerformAction(EDHCivilianAction Action, UBlackboardComponent& Board, float DeltaSeconds)
{
    const APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!Player || GetHorizontalDistanceTo(Player) >= LookRadius)
    {
        LookTime = 0.f;
    }
    if (Action == EDHCivilianAction::React && Player)
    {
        LookTime += DeltaSeconds;
        const FVector Relative = Player->GetActorLocation() - GetActorLocation();
        Face(Relative, DeltaSeconds);
        if (!bSeated && Relative.Size2D() < AvoidRadius)
        {
            const FVector Away = -Relative.GetSafeNormal2D();
            const FVector Side = FVector::CrossProduct(FVector::UpVector, Away);
            // Gain separation while stepping aside, instead of orbiting a stationary player.
            for (const FVector& Option : {(Away + Side).GetSafeNormal(), (Away - Side).GetSafeNormal(), Away})
            {
                if (CanStep(Option))
                {
                    AddMovementInput(Option);
                    break;
                }
            }
        }
    }
    else if (Action == EDHCivilianAction::Sit)
    {
        AttentionYaw = 0.f;
    }
    else if (Action == EDHCivilianAction::Walk && Route)
    {
        int32 Index = Board.GetValueAsInt(UDHCivilianTask::WaypointKey);
        FVector Goal = Route->GetLocationAtSplinePoint(Index, ESplineCoordinateSpace::World);
        if (FVector::Dist2D(GetActorLocation(), Goal) <= ArrivalRadius)
        {
            Index = (Index + 1) % Route->GetNumberOfSplinePoints();
            Board.SetValueAsInt(UDHCivilianTask::WaypointKey, Index);
            Goal = Route->GetLocationAtSplinePoint(Index, ESplineCoordinateSpace::World);
        }
        Board.SetValueAsVector(UDHCivilianTask::DestinationKey, Goal);
        const FVector Direction = (Goal - GetActorLocation()).GetSafeNormal2D();
        Face(Direction, DeltaSeconds);
        AddMovementInput(Direction);
    }
}

void ADHCivilian::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (bSeated)
    {
        UpperBody->SetRelativeRotation(FMath::RInterpTo(UpperBody->GetRelativeRotation(),
            FRotator(0, AttentionYaw, 0), DeltaSeconds, TurnSpeed));
        return;
    }
    const float Speed = GetVelocity().Size2D();
    constexpr float Cycle = 2.f * UE_PI;
    WalkPhase = FMath::Fmod(WalkPhase + Speed * DeltaSeconds * Cycle / StrideLength, Cycle);
    const float Angle = SwingDegrees * FMath::Sin(WalkPhase) * FMath::Clamp(Speed / WalkSpeed, 0.f, 1.f);
    for (int32 i = 0; i < Hips.Num(); ++i)
    {
        const float Swing = i == 0 ? Angle : -Angle;
        Hips[i]->SetRelativeRotation(FRotator(Swing, 0, 0));
        Shoulders[i]->SetRelativeRotation(FRotator(-Swing, 0, 0));
    }
}
