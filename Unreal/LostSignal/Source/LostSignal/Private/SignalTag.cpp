#include "SignalTag.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "LostSignalGameMode.h"
#include "UObject/ConstructorHelpers.h"

ASignalTag::ASignalTag()
{
    PrimaryActorTick.bCanEverTick = true;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));

    Pedestal = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Pedestal"));
    Pedestal->SetupAttachment(RootComponent);
    if (CylinderMesh.Succeeded())
    {
        Pedestal->SetStaticMesh(CylinderMesh.Object);
    }
    Pedestal->SetRelativeLocation(FVector(0.0f, 0.0f, 16.0f));
    Pedestal->SetRelativeScale3D(FVector(0.62f, 0.62f, 0.22f));
    Pedestal->SetCollisionProfileName(TEXT("BlockAll"));

    Artifact = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Artifact"));
    Artifact->SetupAttachment(RootComponent);
    if (SphereMesh.Succeeded())
    {
        Artifact->SetStaticMesh(SphereMesh.Object);
    }
    if (CubeMesh.Succeeded())
    {
        Artifact->SetStaticMesh(CubeMesh.Object);
    }
    Artifact->SetRelativeLocation(FVector(0.0f, 0.0f, 95.0f));
    Artifact->SetRelativeScale3D(FVector(0.52f));
    Artifact->SetCollisionProfileName(TEXT("BlockAll"));

    InteractionCollider = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionCollider"));
    InteractionCollider->SetupAttachment(RootComponent);
    InteractionCollider->SetRelativeLocation(FVector(0.0f, 0.0f, 92.0f));
    InteractionCollider->InitSphereRadius(105.0f);
    InteractionCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    InteractionCollider->SetCollisionResponseToAllChannels(ECR_Ignore);
    InteractionCollider->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

void ASignalTag::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    AddActorLocalRotation(FRotator(0.0f, 42.0f * DeltaSeconds, 0.0f));
    Artifact->AddLocalRotation(FRotator(0.0f, 65.0f * DeltaSeconds, 0.0f));
}

void ASignalTag::ApplyVisuals()
{
    const TCHAR* ImportedAssetPath = TEXT("");
    switch (ArtifactType)
    {
        case ESignalArtifactType::Steak:
            ImportedAssetPath = TEXT("/Game/Generated/SM_Tag_CruzSteak.SM_Tag_CruzSteak");
            break;
        case ESignalArtifactType::Snack:
            ImportedAssetPath = TEXT("/Game/Generated/SM_Tag_CaseOh.SM_Tag_CaseOh");
            break;
        case ESignalArtifactType::Replay:
            ImportedAssetPath = TEXT("/Game/Generated/SM_Tag_IShowSpeed.SM_Tag_IShowSpeed");
            break;
        case ESignalArtifactType::Obby:
            ImportedAssetPath = TEXT("/Game/Generated/SM_Tag_KreekCraft.SM_Tag_KreekCraft");
            break;
        case ESignalArtifactType::CrewMemory:
            break;
    }

    if (ImportedAssetPath[0] != TEXT('\0'))
    {
        if (UStaticMesh* ImportedMesh = LoadObject<UStaticMesh>(nullptr, ImportedAssetPath))
        {
            Artifact->SetStaticMesh(ImportedMesh);
            Artifact->SetRelativeLocation(FVector::ZeroVector);
            Artifact->SetRelativeScale3D(FVector::OneVector);
            Pedestal->SetVisibility(false, true);
            return;
        }
    }

    if (ArtifactType == ESignalArtifactType::Snack || ArtifactType == ESignalArtifactType::Obby)
    {
        if (UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")))
        {
            Artifact->SetStaticMesh(Cube);
        }
    }
    else if (UStaticMesh* Sphere = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere")))
    {
        Artifact->SetStaticMesh(Sphere);
        Artifact->SetRelativeScale3D(ArtifactType == ESignalArtifactType::Steak
            ? FVector(0.7f, 0.48f, 0.38f)
            : FVector(0.52f));
    }

    if (UMaterialInstanceDynamic* Material = Artifact->CreateAndSetMaterialInstanceDynamic(0))
    {
        Material->SetVectorParameterValue(TEXT("BaseColor"), TagColor);
        Material->SetVectorParameterValue(TEXT("EmissiveColor"), TagColor * 0.45f);
    }
    if (UMaterialInstanceDynamic* Material = Pedestal->CreateAndSetMaterialInstanceDynamic(0))
    {
        Material->SetVectorParameterValue(TEXT("BaseColor"), TagColor * 0.28f);
    }
}

void ASignalTag::Interact()
{
    if (ALostSignalGameMode* GameMode = GetWorld() ? Cast<ALostSignalGameMode>(GetWorld()->GetAuthGameMode()) : nullptr)
    {
        GameMode->CollectSignalTag();
    }
    Destroy();
}
