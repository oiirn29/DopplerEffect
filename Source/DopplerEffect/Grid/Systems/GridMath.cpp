#include "GridMath.h"
#include "Math/UnrealMathUtility.h"

static FORCEINLINE float RoundToIncrement(float Value, float Increment)
{
    return FMath::RoundToFloat(Value / Increment) * Increment;
}

float UGridMath::GridSizeToMeters(EGridSize Size)
{
    switch (Size)
    {
    case EGridSize::Small_25cm:  return 0.25f;
    case EGridSize::Medium_50cm: return 0.50f;
    case EGridSize::Large_100cm: return 1.00f;
    default: return 0.50f;
    }
}

FVector UGridMath::SnapWorldPositionToGrid(const FVector& WorldPos, EGridSize Size)
{
    const float Cm = GridSizeToMeters(Size) * 100.0f; // UE units are cm
    return FVector(
        RoundToIncrement(WorldPos.X, Cm),
        RoundToIncrement(WorldPos.Y, Cm),
        RoundToIncrement(WorldPos.Z, Cm)
    );
}