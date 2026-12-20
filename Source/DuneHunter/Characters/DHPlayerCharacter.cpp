#include "Characters/DHPlayerCharacter.h"

#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"

ADHPlayerCharacter::ADHPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    // Match the Third Person mannequin's capsule, origin and forward axis.
    constexpr float CapsuleRadius = 42.f;
    constexpr float CapsuleHalfHeight = 96.f;
    constexpr float MeshYaw = -90.f;
    GetCapsuleComponent()->InitCapsuleSize(CapsuleRadius, CapsuleHalfHeight);
    GetMesh()->SetRelativeLocationAndRotation(FVector::DownVector * CapsuleHalfHeight, FRotator(0.f, MeshYaw, 0.f));

    bUseControllerRotationYaw = false;
    UCharacterMovementComponent* Movement = GetCharacterMovement();
    Movement->GetNavAgentPropertiesRef().bCanCrouch = true;
    Movement->bOrientRotationToMovement = true;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(GetRootComponent());
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bDoCollisionTest = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
    UpdateCamera();
}

void ADHPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();
    if (BodyMesh)
    {
        GetMesh()->SetSkeletalMeshAsset(BodyMesh);
        GetMesh()->SetAnimInstanceClass(BodyAnimation);
    }
    UpdateMovement();
    UpdateCamera();
}

void ADHPlayerCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const float Target = bIsAiming ? 1.f : 0.f;
    if (AimAlpha != Target)
    {
        AimAlpha = FMath::FInterpConstantTo(AimAlpha, Target, DeltaSeconds, 1.f / AimDuration);
        UpdateCamera();
    }
}

void ADHPlayerCharacter::UpdateCamera()
{
    const float Blend = FMath::SmoothStep(0.f, 1.f, AimAlpha);
    CameraBoom->TargetArmLength = FMath::Lerp(FollowDistance, AimDistance, Blend);
    CameraBoom->SocketOffset = FMath::Lerp(FollowOffset, AimOffset, Blend);
    FollowCamera->SetFieldOfView(FMath::Lerp(FollowFOV, AimFOV, Blend));
}

void ADHPlayerCharacter::UpdateMovement()
{
    UCharacterMovementComponent* Movement = GetCharacterMovement();
    Movement->bOrientRotationToMovement = !bIsAiming;
    bUseControllerRotationYaw = bIsAiming;
    Movement->MaxWalkSpeed = bIsAiming ? AimSpeed : (bSprintHeld ? SprintSpeed : WalkSpeed);
    // CharacterMovement selects this speed until there is room to stand up.
    Movement->MaxWalkSpeedCrouched = FMath::Min(CrouchSpeed, Movement->MaxWalkSpeed);
}

void ADHPlayerCharacter::StartSprint()
{
    bSprintHeld = true;
    UpdateMovement();
}

void ADHPlayerCharacter::StopSprint()
{
    bSprintHeld = false;
    UpdateMovement();
}

void ADHPlayerCharacter::StartAim()
{
    bIsAiming = true;
    UpdateMovement();
}

void ADHPlayerCharacter::StopAim()
{
    bIsAiming = false;
    UpdateMovement();
}

void ADHPlayerCharacter::StartCrouch()
{
    Crouch();
}

void ADHPlayerCharacter::StopCrouch()
{
    UnCrouch();
}
