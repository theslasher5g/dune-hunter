#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DHPlayerCharacter.generated.h"

class UAnimInstance;
class UCameraComponent;
class UEnhancedInputLocalPlayerSubsystem;
class UInputMappingContext;
class USkeletalMesh;
class USpringArmComponent;
struct FInputActionValue;

UCLASS()
class DUNEHUNTER_API ADHPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ADHPlayerCharacter();
    virtual void Tick(float DeltaSeconds) override;
    virtual void PawnClientRestart() override;
    virtual void UnPossessed() override;

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board")
    TObjectPtr<class UInteractionComponent> Interaction;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board")
    TObjectPtr<class UBountyComponent> Bounty;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat")
    TObjectPtr<class UWeaponComponent> Blaster;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat")
    TObjectPtr<class UHealthComponent> Health;

    UPROPERTY(EditDefaultsOnly, Category="Combat", meta=(ClampMin="0.01", Units="s"))
    float RespawnDelay = 2.f;

    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditDefaultsOnly, Category="Appearance")
    TObjectPtr<USkeletalMesh> BodyMesh;

    UPROPERTY(EditDefaultsOnly, Category="Appearance")
    TSubclassOf<UAnimInstance> BodyAnimation;

    UPROPERTY(EditDefaultsOnly, Category="Movement", meta=(ClampMin="0", Units="cm/s"))
    float WalkSpeed = 450.f;

    UPROPERTY(EditDefaultsOnly, Category="Movement", meta=(ClampMin="0", Units="cm/s"))
    float SprintSpeed = 750.f;

    UPROPERTY(EditDefaultsOnly, Category="Movement", meta=(ClampMin="0", Units="cm/s"))
    float AimSpeed = 275.f;

    UPROPERTY(EditDefaultsOnly, Category="Movement", meta=(ClampMin="0", Units="cm/s"))
    float CrouchSpeed = 180.f;

    UPROPERTY(EditDefaultsOnly, Category="Camera", meta=(ClampMin="0", Units="cm"))
    float FollowDistance = 350.f;

    UPROPERTY(EditDefaultsOnly, Category="Camera", meta=(ClampMin="0", Units="cm"))
    float AimDistance = 185.f;

    UPROPERTY(EditDefaultsOnly, Category="Camera")
    FVector FollowOffset = FVector(0.f, 0.f, 60.f);

    UPROPERTY(EditDefaultsOnly, Category="Camera")
    FVector AimOffset = FVector(0.f, 65.f, 65.f);

    UPROPERTY(EditDefaultsOnly, Category="Camera", meta=(ClampMin="5", ClampMax="170"))
    float FollowFOV = 90.f;

    UPROPERTY(EditDefaultsOnly, Category="Camera", meta=(ClampMin="5", ClampMax="170"))
    float AimFOV = 65.f;

    UPROPERTY(EditDefaultsOnly, Category="Camera", meta=(ClampMin="0.01", Units="s"))
    float AimDuration = 0.2f;

    UPROPERTY(EditDefaultsOnly, Category="Input", meta=(ClampMin="0"))
    float MouseSensitivity = 0.12f;

    UPROPERTY(EditDefaultsOnly, Category="Input", meta=(ClampMin="0"))
    float StickDegreesPerSecond = 165.f;

    UPROPERTY(EditDefaultsOnly, Category="Input", meta=(ClampMin="0", ClampMax="0.95"))
    float StickDeadZone = 0.15f;

    UPROPERTY(EditDefaultsOnly, Category="Input")
    int32 MappingPriority = 0;

    UPROPERTY(BlueprintReadOnly, Category="Movement")
    bool bIsAiming = false;

private:
    void FireBlaster();
    void Interact();

    UFUNCTION()
    void HandleDeath();

    void Respawn();
    FTimerHandle RespawnTimer;

    UPROPERTY(Transient)
    TObjectPtr<UInputMappingContext> PlayerMappings;

    TWeakObjectPtr<UEnhancedInputLocalPlayerSubsystem> ActiveSubsystem;
    bool bSprintHeld = false;
    float AimAlpha = 0.f;

    void RemovePlayerMappings();
    void Move(const FInputActionValue& Value);
    void LookMouse(const FInputActionValue& Value);
    void LookStick(const FInputActionValue& Value);
    void StartSprint();
    void StopSprint();
    void StartAim();
    void StopAim();
    void StartCrouch();
    void StopCrouch();
    void UpdateMovement();
    void UpdateCamera();
};
