#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "LostSignalGameMode.generated.h"

class AExitBeacon;

UCLASS()
class LOSTSIGNAL_API ALostSignalGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ALostSignalGameMode();
    virtual void BeginPlay() override;

    void CollectSignalTag();
    void ActivateExit();

    int32 GetTagsCollected() const { return TagsCollected; }
    int32 GetTotalTags() const { return TotalTags; }
    bool IsExitUnlocked() const { return bExitUnlocked; }
    bool IsGameCompleted() const { return bGameCompleted; }

private:
    void BuildStation();
    void SpawnSignalTags();

    int32 TagsCollected = 0;
    int32 TotalTags = 5;
    bool bExitUnlocked = false;
    bool bGameCompleted = false;
    UPROPERTY()
    TObjectPtr<AExitBeacon> ExitBeacon;
};
