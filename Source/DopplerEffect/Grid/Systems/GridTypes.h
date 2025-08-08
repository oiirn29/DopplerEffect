#pragma once
#include "CoreMinimal.h"
#include "GridTypes.generated.h"

UENUM(BlueprintType)
enum class EGridSize : uint8
{
    Small_25cm  UMETA(DisplayName="Small (25 cm)"),
    Medium_50cm UMETA(DisplayName="Medium (50 cm)"),
    Large_100cm UMETA(DisplayName="Large (100 cm)")
};