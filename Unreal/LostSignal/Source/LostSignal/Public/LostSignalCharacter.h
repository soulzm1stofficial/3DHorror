#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "LostSignalCharacter.generated.h"

UCLASS()
class LOSTSIGNAL_API ALostSignalCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ALostSignalCharacter();
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    float GetStaminaPercent() const { return Stamina / MaxStamina; }
    const FString& GetCurrentPrompt() const { return CurrentPrompt; }

protected:
    virtual void BeginPlay() override;

private:
    void MoveForward(float Value);
    void MoveRight(float Value);
    void StartSprint();
    void StopSprint();
    void ToggleFlashlight();
    void Interact();
    void RestartLevel();
    void UpdateInteractionPrompt();

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<class UCameraComponent> Camera;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<class USpotLightComponent> Flashlight;

    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float WalkSpeed = 460.0f;

    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float SprintSpeed = 790.0f;

    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float MaxStamina = 100.0f;

    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float StaminaDrainPerSecond = 28.0f;

    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float StaminaRecoveryPerSecond = 20.0f;

    float Stamina = 100.0f;
    bool bWantsToSprint = false;
    FString CurrentPrompt;
};
