#include "LostSignalHUD.h"

#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "LostSignalCharacter.h"
#include "LostSignalGameMode.h"

void ALostSignalHUD::DrawLabel(const FString& Text, float X, float Y, float Scale, const FLinearColor& Color)
{
    if (GEngine)
    {
        DrawText(Text, Color.ToFColor(true), X, Y, GEngine->GetSmallFont(), Scale, false);
    }
}

void ALostSignalHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas)
    {
        return;
    }

    const float CenterX = Canvas->SizeX * 0.5f;
    const float CenterY = Canvas->SizeY * 0.5f;
    DrawRect(FLinearColor(0.78f, 1.0f, 0.84f, 0.9f), CenterX - 2.0f, CenterY - 2.0f, 4.0f, 4.0f);

    const ALostSignalCharacter* Player = Cast<ALostSignalCharacter>(PlayerOwner ? PlayerOwner->GetPawn() : nullptr);
    const ALostSignalGameMode* GameMode = GetWorld() ? Cast<ALostSignalGameMode>(GetWorld()->GetAuthGameMode()) : nullptr;

    DrawLabel(TEXT("JOVIAN DRIFT  /  THE HOLLOW SIGNAL"), 24.0f, 24.0f, 1.35f, FLinearColor(0.82f, 0.56f, 0.59f));
    DrawLabel(TEXT("WASD move   SHIFT sprint   SPACE jump   F flashlight   E interact   R restart"),
        24.0f, 48.0f, 1.0f, FLinearColor(0.76f, 0.82f, 0.77f));

    const FString Progress = GameMode
        ? FString::Printf(TEXT("MEMORY BEACONS   %d / %d"), GameMode->GetTagsCollected(), GameMode->GetTotalTags())
        : TEXT("MEMORY BEACONS   0 / 5");
    const float PanelX = Canvas->SizeX - 250.0f;
    DrawLabel(Progress, PanelX, 26.0f, 1.35f, FLinearColor(0.9f, 0.96f, 0.91f));
    if (GameMode && !GameMode->IsGameCompleted() && !GameMode->IsExitUnlocked())
    {
        DrawLabel(TEXT("Recover five glowing memory beacons"), PanelX, 70.0f, 1.0f, FLinearColor(0.76f, 0.72f, 0.75f));
    }

    const float BarWidth = 210.0f;
    DrawRect(FLinearColor(0.12f, 0.17f, 0.14f, 0.9f), PanelX, 52.0f, BarWidth, 8.0f);
    if (GameMode)
    {
        const float FillWidth = BarWidth * static_cast<float>(GameMode->GetTagsCollected()) / GameMode->GetTotalTags();
        DrawRect(FLinearColor(0.42f, 1.0f, 0.63f, 1.0f), PanelX, 52.0f, FillWidth, 8.0f);
    }

    if (Player)
    {
        const float StaminaWidth = 180.0f;
        const float BarX = 24.0f;
        const float BarY = Canvas->SizeY - 37.0f;
        DrawLabel(TEXT("STAMINA"), BarX, BarY - 22.0f, 1.0f, FLinearColor(0.93f, 0.86f, 0.59f));
        DrawRect(FLinearColor(0.12f, 0.17f, 0.14f, 0.9f), BarX, BarY, StaminaWidth, 7.0f);
        DrawRect(FLinearColor(1.0f, 0.82f, 0.4f, 1.0f), BarX, BarY, StaminaWidth * Player->GetStaminaPercent(), 7.0f);
        if (!Player->GetCurrentPrompt().IsEmpty())
        {
            DrawLabel(Player->GetCurrentPrompt(), CenterX - 210.0f, CenterY + 28.0f, 1.2f, FLinearColor::White);
        }
    }

    if (GameMode)
    {
        if (GameMode->IsGameCompleted())
        {
            DrawLabel(TEXT("SIGNAL RESTORED  -  YOU MADE IT OUT"), CenterX - 190.0f, CenterY - 70.0f,
                2.0f, FLinearColor(0.55f, 1.0f, 0.68f));
            DrawLabel(TEXT("Press R to play again"), CenterX - 86.0f, CenterY - 38.0f,
                1.2f, FLinearColor::White);
        }
        else if (GameMode->IsExitUnlocked())
        {
            DrawLabel(TEXT("ALL FILES RECOVERED  -  FIND THE EXIT BEACON"), CenterX - 210.0f, 24.0f,
                1.15f, FLinearColor(0.55f, 1.0f, 0.68f));
        }
    }
}
