#include "LostSignalGameMode.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/SkyLight.h"
#include "Engine/World.h"
#include "ExitBeacon.h"
#include "GameFramework/PlayerController.h"
#include "LostSignalCharacter.h"
#include "LostSignalHUD.h"
#include "SignalTag.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    UStaticMesh* LoadBasicMesh(const TCHAR* Path)
    {
        return LoadObject<UStaticMesh>(nullptr, Path);
    }

    void ApplyTint(UStaticMeshComponent* Component, const FLinearColor& Color)
    {
        if (UMaterialInstanceDynamic* Material = Component->CreateAndSetMaterialInstanceDynamic(0))
        {
            Material->SetVectorParameterValue(TEXT("BaseColor"), Color);
            Material->SetVectorParameterValue(TEXT("EmissiveColor"), Color * 0.12f);
        }
    }

    void SpawnPrimitive(UWorld* World, UStaticMesh* Mesh, const FVector& Location, const FVector& Scale,
        const FLinearColor& Color, bool bBlocksPlayer, bool bApplyMaterial = true, bool bVisible = true)
    {
        if (!World || !Mesh)
        {
            return;
        }

        AStaticMeshActor* Actor = World->SpawnActor<AStaticMeshActor>(Location, FRotator::ZeroRotator);
        if (!Actor)
        {
            return;
        }

        UStaticMeshComponent* Component = Actor->GetStaticMeshComponent();
        Component->SetMobility(EComponentMobility::Movable);
        Component->SetStaticMesh(Mesh);
        Component->SetWorldScale3D(Scale);
        Component->SetCollisionProfileName(bBlocksPlayer ? TEXT("BlockAll") : TEXT("NoCollision"));
        Component->SetVisibility(bVisible, true);
        if (bApplyMaterial)
        {
            ApplyTint(Component, Color);
        }
    }
}

ALostSignalGameMode::ALostSignalGameMode()
{
    DefaultPawnClass = ALostSignalCharacter::StaticClass();
    HUDClass = ALostSignalHUD::StaticClass();
}

void ALostSignalGameMode::BeginPlay()
{
    Super::BeginPlay();
    BuildStation();
    SpawnSignalTags();

    if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
    {
        ALostSignalCharacter* Player = Cast<ALostSignalCharacter>(PlayerController->GetPawn());
        if (!Player)
        {
            FActorSpawnParameters SpawnInfo;
            SpawnInfo.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
            Player = GetWorld()->SpawnActor<ALostSignalCharacter>(FVector(0.0f, -5200.0f, 112.0f), FRotator::ZeroRotator, SpawnInfo);
            if (Player)
            {
                PlayerController->Possess(Player);
            }
        }
        if (Player)
        {
            Player->SetActorLocation(FVector(0.0f, -5200.0f, 112.0f));
            Player->SetActorRotation(FRotator(0.0f, 90.0f, 0.0f));
            PlayerController->SetControlRotation(FRotator(0.0f, 90.0f, 0.0f));
            FInputModeGameOnly InputMode;
            PlayerController->SetInputMode(InputMode);
            PlayerController->bShowMouseCursor = false;
        }
    }
}

void ALostSignalGameMode::BuildStation()
{
    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    UStaticMesh* Cube = LoadBasicMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    UStaticMesh* Sphere = LoadBasicMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    UStaticMesh* Cylinder = LoadBasicMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    SpawnPrimitive(World, Cube, FVector(0.0f, 0.0f, -25.0f), FVector(120.0f, 120.0f, 0.5f),
        FLinearColor(0.045f, 0.045f, 0.055f), true);

    ADirectionalLight* Moonlight = World->SpawnActor<ADirectionalLight>(FVector::ZeroVector, FRotator(-38.0f, -28.0f, 0.0f));
    if (Moonlight)
    {
        Moonlight->GetLightComponent()->SetIntensity(2.2f);
        Moonlight->GetLightComponent()->SetLightColor(FColor(176, 183, 199));
    }

    ASkyLight* Sky = World->SpawnActor<ASkyLight>();
    if (Sky)
    {
        Sky->GetLightComponent()->SetIntensity(0.22f);
    }

    AExponentialHeightFog* Fog = World->SpawnActor<AExponentialHeightFog>();
    if (Fog)
    {
        Fog->GetComponent()->FogDensity = 0.0032f;
        Fog->GetComponent()->FogHeightFalloff = 0.28f;
        Fog->GetComponent()->FogInscatteringColor = FColor(22, 17, 26);
        Fog->GetComponent()->StartDistance = 180.0f;
    }

    const FLinearColor WallColor(0.18f, 0.17f, 0.2f);
    const auto Wall = [World, Cube, &WallColor](float X, float Y, float Width, float Depth)
    {
        SpawnPrimitive(World, Cube, FVector(X, Y, 300.0f), FVector(Width / 100.0f, Depth / 100.0f, 6.0f),
            WallColor, true);
    };

    Wall(0.0f, -5800.0f, 11600.0f, 100.0f);
    Wall(-5800.0f, 0.0f, 100.0f, 11600.0f);
    Wall(5800.0f, 0.0f, 100.0f, 11600.0f);
    Wall(-4000.0f, 5800.0f, 3600.0f, 100.0f);
    Wall(4000.0f, 5800.0f, 3600.0f, 100.0f);

    SpawnPrimitive(World, Cube, FVector(0.0f, 5800.0f, 300.0f), FVector(44.0f, 1.0f, 6.0f),
        FLinearColor::Black, true, false, false);
    SpawnPrimitive(World, Cube, FVector(-2200.0f, 5800.0f, 300.0f), FVector(0.25f, 1.3f, 6.0f),
        FLinearColor(0.32f, 0.25f, 0.3f), true);
    SpawnPrimitive(World, Cube, FVector(2200.0f, 5800.0f, 300.0f), FVector(0.25f, 1.3f, 6.0f),
        FLinearColor(0.32f, 0.25f, 0.3f), true);
    SpawnPrimitive(World, Cube, FVector(0.0f, 5800.0f, 590.0f), FVector(44.0f, 1.3f, 0.2f),
        FLinearColor(0.32f, 0.25f, 0.3f), true);

    for (const float X : { -2000.0f, 2000.0f })
    {
        Wall(X, -3900.0f, 80.0f, 3000.0f);
        Wall(X, -300.0f, 80.0f, 3000.0f);
        Wall(X, 3800.0f, 80.0f, 3000.0f);
    }
    for (const float Y : { -1600.0f, 1600.0f })
    {
        Wall(-4000.0f, Y, 3000.0f, 80.0f);
        Wall(0.0f, Y, 3000.0f, 80.0f);
        Wall(4000.0f, Y, 3000.0f, 80.0f);
    }

    for (const float X : { -4200.0f, 0.0f, 4200.0f })
    {
        for (const float Y : { -4200.0f, 0.0f, 4200.0f })
        {
            SpawnPrimitive(World, Cube, FVector(X, Y, 585.0f), FVector(2.8f, 0.75f, 0.12f),
                FLinearColor(0.48f, 0.56f, 0.61f), false);
        }
    }

    if (Sphere)
    {
        SpawnPrimitive(World, Sphere, FVector(0.0f, 10000.0f, 2300.0f), FVector(28.0f, 28.0f, 28.0f),
            FLinearColor(0.57f, 0.2f, 0.14f), false);
    }
    if (Cylinder)
    {
        SpawnPrimitive(World, Cylinder, FVector(0.0f, -5000.0f, 470.0f), FVector(2.2f, 2.2f, 9.0f),
            FLinearColor(0.46f, 0.39f, 0.38f), false);
        SpawnPrimitive(World, Cylinder, FVector(0.0f, -5000.0f, 100.0f), FVector(2.6f, 2.6f, 1.4f),
            FLinearColor(0.28f, 0.29f, 0.32f), false);
    }

    ExitBeacon = World->SpawnActor<AExitBeacon>(FVector(0.0f, -4650.0f, 0.0f), FRotator::ZeroRotator);
}

void ALostSignalGameMode::SpawnSignalTags()
{
    struct FTagSetup
    {
        const TCHAR* Creator;
        const TCHAR* File;
        const TCHAR* Description;
        ESignalArtifactType Type;
        FLinearColor Color;
        FVector Location;
    };

    const FTagSetup Setups[] = {
        { TEXT("IShowSpeed"), TEXT("The Redline Memory"), TEXT("A voice repeats from the storm beyond the glass."),
            ESignalArtifactType::Replay, FLinearColor(1.0f, 0.23f, 0.32f), FVector(-3200.0f, -3400.0f, 0.0f) },
        { TEXT("CaseOh"), TEXT("The Pantry Memory"), TEXT("The empty pantry radio is still broadcasting."),
            ESignalArtifactType::Snack, FLinearColor(1.0f, 0.75f, 0.28f), FVector(3200.0f, -3400.0f, 0.0f) },
        { TEXT("KreekCraft"), TEXT("The False Route"), TEXT("A false signal points away from the real escape route."),
            ESignalArtifactType::Obby, FLinearColor(0.32f, 0.56f, 1.0f), FVector(0.0f, 500.0f, 0.0f) },
        { TEXT("Cruz"), TEXT("The Reactor Memory"), TEXT("A warm pulse survives beneath the station's cold machinery."),
            ESignalArtifactType::CrewMemory, FLinearColor(1.0f, 0.42f, 0.28f), FVector(-3200.0f, 4000.0f, 0.0f) },
        { TEXT("Steak"), TEXT("The Crew Memory"), TEXT("A final crew recording waits near the observation window."),
            ESignalArtifactType::Steak, FLinearColor(0.88f, 0.3f, 0.36f), FVector(3200.0f, 4000.0f, 0.0f) }
    };

    for (const FTagSetup& Setup : Setups)
    {
        ASignalTag* Tag = GetWorld()->SpawnActor<ASignalTag>(Setup.Location, FRotator::ZeroRotator);
        if (!Tag)
        {
            continue;
        }
        Tag->CreatorName = Setup.Creator;
        Tag->FileName = Setup.File;
        Tag->FlavorText = Setup.Description;
        Tag->ArtifactType = Setup.Type;
        Tag->TagColor = Setup.Color;
        Tag->ApplyVisuals();
    }
}

void ALostSignalGameMode::CollectSignalTag()
{
    if (bGameCompleted)
    {
        return;
    }
    TagsCollected = FMath::Min(TagsCollected + 1, TotalTags);
    bExitUnlocked = TagsCollected >= TotalTags;
    if (bExitUnlocked && ExitBeacon)
    {
        ExitBeacon->SetUnlocked(true);
    }
}

void ALostSignalGameMode::ActivateExit()
{
    if (bExitUnlocked)
    {
        bGameCompleted = true;
    }
}
