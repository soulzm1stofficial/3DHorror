#include "ExitBeacon.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/StaticMesh.h"
#include "LostSignalGameMode.h"
#include "UObject/ConstructorHelpers.h"

AExitBeacon::AExitBeacon()
{
    PrimaryActorTick.bCanEverTick = true;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));

    Base = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Base"));
    Base->SetupAttachment(RootComponent);
    if (CylinderMesh.Succeeded())
    {
        Base->SetStaticMesh(CylinderMesh.Object);
    }
    Base->SetRelativeLocation(FVector(0.0f, 0.0f, 18.0f));
    Base->SetRelativeScale3D(FVector(1.6f, 1.6f, 0.25f));
    Base->SetCollisionProfileName(TEXT("BlockAll"));

    BeaconMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Beacon"));
    BeaconMesh->SetupAttachment(RootComponent);
    if (SphereMesh.Succeeded())
    {
        BeaconMesh->SetStaticMesh(SphereMesh.Object);
    }
    BeaconMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 145.0f));
    BeaconMesh->SetRelativeScale3D(FVector(0.38f));
    BeaconMesh->SetCollisionProfileName(TEXT("BlockAll"));

    InteractionCollider = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionCollider"));
    InteractionCollider->SetupAttachment(RootComponent);
    InteractionCollider->SetRelativeLocation(FVector(0.0f, 0.0f, 140.0f));
    InteractionCollider->InitSphereRadius(180.0f);
    InteractionCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    InteractionCollider->SetCollisionResponseToAllChannels(ECR_Ignore);
    InteractionCollider->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

    BeaconLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("BeaconLight"));
    BeaconLight->SetupAttachment(RootComponent);
    BeaconLight->SetRelativeLocation(FVector(0.0f, 0.0f, 245.0f));
    BeaconLight->SetLightColor(FLinearColor(0.24f, 1.0f, 0.5f));
    BeaconLight->SetAttenuationRadius(1500.0f);
    BeaconLight->SetIntensity(0.0f);
}

void AExitBeacon::BeginPlay()
{
    Super::BeginPlay();
    if (UStaticMesh* ImportedMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Generated/SM_ExitBeacon.SM_ExitBeacon")))
    {
        Base->SetStaticMesh(ImportedMesh);
        Base->SetRelativeLocation(FVector::ZeroVector);
        Base->SetRelativeScale3D(FVector::OneVector);
        BeaconMesh->SetVisibility(false, true);
        return;
    }

    if (UMaterialInstanceDynamic* Material = BeaconMesh->CreateAndSetMaterialInstanceDynamic(0))
    {
        Material->SetVectorParameterValue(TEXT("BaseColor"), FLinearColor(0.2f, 1.0f, 0.52f));
        Material->SetVectorParameterValue(TEXT("EmissiveColor"), FLinearColor(0.1f, 0.8f, 0.35f));
    }
}

void AExitBeacon::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    BeaconMesh->AddLocalRotation(FRotator(0.0f, 70.0f * DeltaSeconds, 0.0f));
}

void AExitBeacon::Interact()
{
    if (ALostSignalGameMode* GameMode = GetWorld() ? Cast<ALostSignalGameMode>(GetWorld()->GetAuthGameMode()) : nullptr)
    {
        GameMode->ActivateExit();
    }
}

void AExitBeacon::SetUnlocked(bool bUnlocked)
{
    BeaconLight->SetIntensity(bUnlocked ? 6500.0f : 0.0f);
}
