
#pragma once

# include "Data/PMDoorStates.h"

UENUM(BlueprintType)
enum class EDoorStates : uint8
{
    EDS_None UMETA(DisplayName = "None"),
    EDS_Closed UMETA(DisplayName = "Closed"),
    EDS_Open UMETA(DisplayName = "Open"),
    EDS_Closing UMETA(DisplayName = "Closing"),
    EDS_Opening UMETA(DisplayName = "Opening")
};