#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GridTypes.h"
#include "BuildSystemComponent.generated.h"

class ABlockBase;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class DOPPLEREFFECT_API UBuildSystemComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UBuildSystemComponent();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Build")
    EGridSize CurrentGridSize = EGridSize::Large_100cm;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Build")
    TSubclassOf<ABlockBase> BlockClass;

    UFUNCTION(BlueprintCallable)
    bool TryPlace();

protected:
    bool LineTraceFromView(FHitResult& OutHit) const;
};