#include "BuildSystemComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/PlayerController.h"
#include "GridMath.h"
#include "BlockBase.h"

UBuildSystemComponent::UBuildSystemComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

bool UBuildSystemComponent::LineTraceFromView(FHitResult& OutHit) const
{
    if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
    {
        FVector Start; FRotator Rot;
        PC->GetPlayerViewPoint(Start, Rot);
        const FVector End = Start + Rot.Vector() * 5000.f;

        FCollisionQueryParams Params(SCENE_QUERY_STAT(BuildTrace), false);
        return GetWorld()->LineTraceSingleByChannel(OutHit, Start, End, ECC_Visibility, Params);
    }
    return false;
}

bool UBuildSystemComponent::TryPlace()
{
    if (!BlockClass) return false;

    FHitResult Hit;
    if (!LineTraceFromView(Hit)) return false;

    const FVector Snapped = UGridMath::SnapWorldPositionToGrid(Hit.ImpactPoint, CurrentGridSize);
    const FRotator Rot = Hit.ImpactNormal.Rotation();
    const FTransform SpawnTM(Rot, Snapped);

    ABlockBase* NewBlock = GetWorld()->SpawnActorDeferred<ABlockBase>(BlockClass, SpawnTM, nullptr, nullptr,
        ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
    if (!NewBlock) return false;

    NewBlock->GridSize = CurrentGridSize;
    UGameplayStatics::FinishSpawningActor(NewBlock, SpawnTM);
    return true;
}