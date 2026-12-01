
#pragma once

#include "PMDoorRequeriment.h"

UENUM(BlueprintType)
enum class EDoorRequerimentType : uint8
{
    EDR_None UMETA(DisplayName = "None"),
    EDR_Key UMETA(DisplayName = "Key"),
    EDR_Victory UMETA(DisplayName = "Victory Condition")
};