#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "LostSignalHUD.generated.h"

UCLASS()
class LOSTSIGNAL_API ALostSignalHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;

private:
    void DrawLabel(const FString& Text, float X, float Y, float Scale, const FLinearColor& Color);
};
