
#pragma once

#include "Data/PMUserInterfaceTypes.h"

UENUM(BlueprintType)
enum class EUInterfaceType : uint8
{
    EUIT_None UMETA(DisplayName = "None"),
    EUIT_Menu UMETA(DisplayName = "Menu"),
    EUIT_Loading UMETA(DisplayName = "Loading"),
    EUIT_Comic UMETA(DisplayName = "Comic"),
    EUIT_HUD UMETA(DisplayName = "HUD"),
    EUIT_GameOver UMETA(DisplayName = "Game Over")
};