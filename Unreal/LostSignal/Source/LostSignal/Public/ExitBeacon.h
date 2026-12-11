#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ExitBeacon.generated.h"

class UStaticMeshComponent;
class USphereComponent;
class UPointLightComponent;

UCLASS()
class LOSTSIGNAL_API AExitBeacon : public AActor
{
    GENERATED_BODY()

public:
    AExitBeacon();
    virtual void Tick(float DeltaSeconds) override;
    void Interact();
    void SetUnlocked(bool bUnlocked);

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, Category="Beacon")
    TObjectPtr<UStaticMeshComponent> Base;

    UPROPERTY(VisibleAnywhere, Category="Beacon")
    TObjectPtr<UStaticMeshComponent> BeaconMesh;

    UPROPERTY(VisibleAnywhere, Category="Beacon")
    TObjectPtr<USphereComponent> InteractionCollider;

    UPROPERTY(VisibleAnywhere, Category="Beacon")
    TObjectPtr<UPointLightComponent> BeaconLight;
};
