#include "LostSignalCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "Components/SpotLightComponent.h"
#include "Engine/World.h"
#include "ExitBeacon.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "LostSignalGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "SignalTag.h"

ALostSignalCharacter::ALostSignalCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    bUseControllerRotationYaw = true;
    GetCharacterMovement()->bOrientRotationToMovement = false;
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    Camera->SetupAttachment(GetCapsuleComponent());
    Camera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
    Camera->bUsePawnControlRotation = true;

    Flashlight = CreateDefaultSubobject<USpotLightComponent>(TEXT("Flashlight"));
    Flashlight->SetupAttachment(Camera);
    Flashlight->SetRelativeLocation(FVector(25.0f, 0.0f, -8.0f));
    Flashlight->SetIntensity(24000.0f);
    Flashlight->SetAttenuationRadius(3300.0f);
    Flashlight->SetInnerConeAngle(17.0f);
    Flashlight->SetOuterConeAngle(31.0f);
    Flashlight->SetVisibility(false);
}

void ALostSignalCharacter::BeginPlay()
{
    Super::BeginPlay();
    Stamina = MaxStamina;
}

void ALostSignalCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    const bool bMoving = GetVelocity().SizeSquared2D() > 25.0f;
    if (bWantsToSprint && bMoving && Stamina > 0.0f)
    {
        Stamina = FMath::Max(0.0f, Stamina - StaminaDrainPerSecond * DeltaSeconds);
    }
    else
    {
        Stamina = FMath::Min(MaxStamina, Stamina + StaminaRecoveryPerSecond * DeltaSeconds);
    }
    GetCharacterMovement()->MaxWalkSpeed = bWantsToSprint && Stamina > 0.0f ? SprintSpeed : WalkSpeed;

    UpdateInteractionPrompt();
}

void ALostSignalCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ALostSignalCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ALostSignalCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &APawn::AddControllerYawInput);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &APawn::AddControllerPitchInput);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &ALostSignalCharacter::StartSprint);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &ALostSignalCharacter::StopSprint);
    PlayerInputComponent->BindAction(TEXT("Flashlight"), IE_Pressed, this, &ALostSignalCharacter::ToggleFlashlight);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &ALostSignalCharacter::Interact);
    PlayerInputComponent->BindAction(TEXT("Restart"), IE_Pressed, this, &ALostSignalCharacter::RestartLevel);
}

void ALostSignalCharacter::MoveForward(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        AddMovementInput(FRotationMatrix(FRotator(0.0f, Controller->GetControlRotation().Yaw, 0.0f)).GetUnitAxis(EAxis::X), Value);
    }
}

void ALostSignalCharacter::MoveRight(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        AddMovementInput(FRotationMatrix(FRotator(0.0f, Controller->GetControlRotation().Yaw, 0.0f)).GetUnitAxis(EAxis::Y), Value);
    }
}

void ALostSignalCharacter::StartSprint()
{
    bWantsToSprint = true;
}

void ALostSignalCharacter::StopSprint()
{
    bWantsToSprint = false;
}

void ALostSignalCharacter::ToggleFlashlight()
{
    Flashlight->ToggleVisibility();
}

void ALostSignalCharacter::Interact()
{
    FHitResult Hit;
    const FVector Start = Camera->GetComponentLocation();
    const FVector End = Start + Camera->GetForwardVector() * 420.0f;
    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(InteractTrace), false, this);
    if (!GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, QueryParams))
    {
        return;
    }

    if (ASignalTag* Tag = Cast<ASignalTag>(Hit.GetActor()))
    {
        Tag->Interact();
    }
    else if (AExitBeacon* Beacon = Cast<AExitBeacon>(Hit.GetActor()))
    {
        Beacon->Interact();
    }
}

void ALostSignalCharacter::RestartLevel()
{
    if (GetWorld())
    {
        UGameplayStatics::OpenLevel(this, FName(TEXT("/Engine/Maps/Entry")));
    }
}

void ALostSignalCharacter::UpdateInteractionPrompt()
{
    CurrentPrompt.Reset();
    FHitResult Hit;
    const FVector Start = Camera->GetComponentLocation();
    const FVector End = Start + Camera->GetForwardVector() * 420.0f;
    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(InteractionPrompt), false, this);
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, QueryParams))
    {
        if (const ASignalTag* Tag = Cast<ASignalTag>(Hit.GetActor()))
        {
            CurrentPrompt = FString::Printf(TEXT("E  Recover %s - %s"), *Tag->CreatorName, *Tag->FileName);
        }
        else if (Cast<AExitBeacon>(Hit.GetActor()))
        {
            const ALostSignalGameMode* GameMode = Cast<ALostSignalGameMode>(GetWorld()->GetAuthGameMode());
            CurrentPrompt = GameMode && GameMode->IsExitUnlocked()
                ? TEXT("E  Activate the exit beacon")
                : TEXT("Recover all five memory beacons to activate the rocket");
        }
    }
}
