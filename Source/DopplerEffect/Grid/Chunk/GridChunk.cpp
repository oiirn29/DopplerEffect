#include "GridChunk.h"
#include "BlockBase.h"

AGridChunk::AGridChunk()
{
    Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    RootComponent = Root;
}

void AGridChunk::RegisterBlock(ABlockBase* Block)
{
    if (!IsValid(Block)) return;
    Blocks.Add(Block);
}

void AGridChunk::UnregisterBlock(ABlockBase* Block)
{
    if (!IsValid(Block)) return;
    Blocks.Remove(Block);
    if (Blocks.Num() == 0)
    {
        Destroy();
    }
}