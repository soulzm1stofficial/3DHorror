#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SignalTag.generated.h"

class UStaticMeshComponent;
class USphereComponent;

UENUM(BlueprintType)
enum class ESignalArtifactType : uint8
{
    Steak,
    Snack,
    Replay,
    Obby,
    CrewMemory
};

UCLASS()
class LOSTSIGNAL_API ASignalTag : public AActor
{
    GENERATED_BODY()

public:
    ASignalTag();
    virtual void Tick(float DeltaSeconds) override;

    void Interact();
    void ApplyVisuals();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Signal")
    FString CreatorName = TEXT("Unknown Creator");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Signal")
    FString FileName = TEXT("Lost Signal");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Signal")
    FString FlavorText;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Signal")
    FLinearColor TagColor = FLinearColor(0.35f, 1.0f, 0.62f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Signal")
    ESignalArtifactType ArtifactType = ESignalArtifactType::Steak;

protected:
    UPROPERTY(VisibleAnywhere, Category="Signal")
    TObjectPtr<UStaticMeshComponent> Pedestal;

    UPROPERTY(VisibleAnywhere, Category="Signal")
    TObjectPtr<UStaticMeshComponent> Artifact;

    UPROPERTY(VisibleAnywhere, Category="Signal")
    TObjectPtr<USphereComponent> InteractionCollider;
};
