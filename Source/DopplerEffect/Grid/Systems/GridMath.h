#pragma once
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GridTypes.h"
#include "GridMath.generated.h"

UCLASS()
class DOPPLEREFFECT_API UGridMath : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintPure, Category="Grid")
    static float GridSizeToMeters(EGridSize Size);

    UFUNCTION(BlueprintPure, Category="Grid")
    static FVector SnapWorldPositionToGrid(const FVector& WorldPos, EGridSize Size);
};