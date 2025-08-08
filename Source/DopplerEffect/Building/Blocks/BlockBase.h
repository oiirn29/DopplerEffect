#pragma once
#include "CoreMinimal.h"
#include "GridTypes.h"
#include "GameFramework/Actor.h"
#include "BlockBase.generated.h"

UCLASS(Blueprintable)
class DOPPLEREFFECT_API ABlockBase : public AActor
{
    GENERATED_BODY()

public:
    ABlockBase();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Block")
    EGridSize GridSize = EGridSize::Large_100cm;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    USceneComponent* Root;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    UStaticMeshComponent* Mesh;
};