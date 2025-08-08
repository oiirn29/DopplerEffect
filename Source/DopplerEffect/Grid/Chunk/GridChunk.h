#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GridChunk.generated.h"

class ABlockBase;

UCLASS()
class DOPPLEREFFECT_API AGridChunk : public AActor
{
    GENERATED_BODY()

public:
    AGridChunk();

    UFUNCTION(BlueprintCallable)
    void RegisterBlock(ABlockBase* Block);

    UFUNCTION(BlueprintCallable)
    void UnregisterBlock(ABlockBase* Block);

protected:
    UPROPERTY(VisibleAnywhere)
    USceneComponent* Root;

    UPROPERTY()
    TSet<TWeakObjectPtr<ABlockBase>> Blocks;
};