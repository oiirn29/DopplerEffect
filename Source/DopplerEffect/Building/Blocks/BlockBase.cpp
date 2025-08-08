#include "BlockBase.h"
#include "Components/StaticMeshComponent.h"

ABlockBase::ABlockBase()
{
    Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    RootComponent = Root;

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    Mesh->SetupAttachment(Root);
    Mesh->SetMobility(EComponentMobility::Static);
}