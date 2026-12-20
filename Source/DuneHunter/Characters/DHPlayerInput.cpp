#include "DHPlayerCharacter.h"

#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputCoreTypes.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"

void ADHPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    UEnhancedInputComponent* Input = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
    PlayerMappings = NewObject<UInputMappingContext>(this);

    // The context owns the actions and modifiers for this particular pawn.
    auto Action = [this](FName Name, EInputActionValueType Type)
    {
        UInputAction* Result = NewObject<UInputAction>(PlayerMappings, Name);
        Result->ValueType = Type;
        return Result;
    };
    auto MapStick = [this](UInputAction* StickAction, FKey Key)
    {
        UInputModifierDeadZone* Zone = NewObject<UInputModifierDeadZone>(PlayerMappings);
        Zone->Type = EDeadZoneType::Radial;
        Zone->LowerThreshold = StickDeadZone;
        PlayerMappings->MapKey(StickAction, Key).Modifiers.Add(Zone);
    };

    UInputAction* Movement = Action(TEXT("IA_Move"), EInputActionValueType::Axis2D);
    Movement->AccumulationBehavior = EInputActionAccumulationBehavior::Cumulative;
    PlayerMappings->MapKey(Movement, EKeys::D);
    PlayerMappings->MapKey(Movement, EKeys::A).Modifiers.Add(NewObject<UInputModifierNegate>(PlayerMappings));
    PlayerMappings->MapKey(Movement, EKeys::W).Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(PlayerMappings));
    FEnhancedActionKeyMapping& Back = PlayerMappings->MapKey(Movement, EKeys::S);
    Back.Modifiers.Add(NewObject<UInputModifierNegate>(PlayerMappings));
    Back.Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(PlayerMappings));
    MapStick(Movement, EKeys::Gamepad_Left2D);
    Input->BindAction(Movement, ETriggerEvent::Triggered, this, &ADHPlayerCharacter::Move);

    UInputAction* Mouse = Action(TEXT("IA_LookMouse"), EInputActionValueType::Axis2D);
    PlayerMappings->MapKey(Mouse, EKeys::Mouse2D);
    Input->BindAction(Mouse, ETriggerEvent::Triggered, this, &ADHPlayerCharacter::LookMouse);

    UInputAction* Stick = Action(TEXT("IA_LookStick"), EInputActionValueType::Axis2D);
    MapStick(Stick, EKeys::Gamepad_Right2D);
    Input->BindAction(Stick, ETriggerEvent::Triggered, this, &ADHPlayerCharacter::LookStick);

    using FHandler = void (ADHPlayerCharacter::*)();
    auto BindHold = [&](FName Name, FKey Key, FKey GamepadKey, FHandler Press, FHandler Release)
    {
        UInputAction* Hold = Action(Name, EInputActionValueType::Boolean);
        PlayerMappings->MapKey(Hold, Key);
        PlayerMappings->MapKey(Hold, GamepadKey);
        Input->BindAction(Hold, ETriggerEvent::Started, this, Press);
        Input->BindAction(Hold, ETriggerEvent::Completed, this, Release);
        Input->BindAction(Hold, ETriggerEvent::Canceled, this, Release);
    };
    BindHold(TEXT("IA_Sprint"), EKeys::LeftShift, EKeys::Gamepad_LeftThumbstick,
        &ADHPlayerCharacter::StartSprint, &ADHPlayerCharacter::StopSprint);
    BindHold(TEXT("IA_Crouch"), EKeys::LeftControl, EKeys::Gamepad_FaceButton_Right,
        &ADHPlayerCharacter::StartCrouch, &ADHPlayerCharacter::StopCrouch);
    BindHold(TEXT("IA_Aim"), EKeys::RightMouseButton, EKeys::Gamepad_LeftTrigger,
        &ADHPlayerCharacter::StartAim, &ADHPlayerCharacter::StopAim);
    BindHold(TEXT("IA_Jump"), EKeys::SpaceBar, EKeys::Gamepad_FaceButton_Bottom,
        &ADHPlayerCharacter::Jump, &ADHPlayerCharacter::StopJumping);

    UInputAction* Fire = Action(TEXT("IA_Fire"), EInputActionValueType::Boolean);
    PlayerMappings->MapKey(Fire, EKeys::LeftMouseButton);
    PlayerMappings->MapKey(Fire, EKeys::Gamepad_RightTrigger);
    Input->BindAction(Fire, ETriggerEvent::Triggered, this, &ADHPlayerCharacter::FireBlaster);

    UInputAction* Use = Action(TEXT("IA_Interact"), EInputActionValueType::Boolean);
    PlayerMappings->MapKey(Use, EKeys::E);
    PlayerMappings->MapKey(Use, EKeys::Gamepad_FaceButton_Left);
    Input->BindAction(Use, ETriggerEvent::Started, this, &ADHPlayerCharacter::Interact);
}

void ADHPlayerCharacter::PawnClientRestart()
{
    RemovePlayerMappings();
    Super::PawnClientRestart();
    APlayerController* PC = Cast<APlayerController>(GetController());
    if (PC && PlayerMappings)
    {
        ActiveSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());
        if (ActiveSubsystem.IsValid())
        {
            ActiveSubsystem->AddMappingContext(PlayerMappings, MappingPriority);
        }
    }
}

void ADHPlayerCharacter::RemovePlayerMappings()
{
    if (ActiveSubsystem.IsValid() && PlayerMappings)
    {
        ActiveSubsystem->RemoveMappingContext(PlayerMappings);
    }
    ActiveSubsystem.Reset();
}

void ADHPlayerCharacter::UnPossessed()
{
    RemovePlayerMappings();
    StopJumping();
    StopCrouch();
    StopSprint();
    StopAim();
    Super::UnPossessed();
}

void ADHPlayerCharacter::EndPlay(const EEndPlayReason::Type Reason)
{
    RemovePlayerMappings();
    Super::EndPlay(Reason);
}

void ADHPlayerCharacter::Move(const FInputActionValue& Value)
{
    const FVector2D Axis = Value.Get<FVector2D>();
    const FRotator Yaw(0.f, GetControlRotation().Yaw, 0.f);
    const FVector Direction = Yaw.RotateVector(FVector(Axis.Y, Axis.X, 0.f));
    AddMovementInput(Direction.GetSafeNormal(), FMath::Min(Direction.Size(), 1.0));
}

void ADHPlayerCharacter::LookMouse(const FInputActionValue& Value)
{
    // Mouse input is already a delta, whereas the stick supplies a rate.
    const FVector2D Delta = Value.Get<FVector2D>() * MouseSensitivity;
    AddControllerYawInput(Delta.X);
    AddControllerPitchInput(-Delta.Y);
}

void ADHPlayerCharacter::LookStick(const FInputActionValue& Value)
{
    const FVector2D Delta = Value.Get<FVector2D>() * StickDegreesPerSecond * GetWorld()->GetDeltaSeconds();
    AddControllerYawInput(Delta.X);
    AddControllerPitchInput(Delta.Y);
}
