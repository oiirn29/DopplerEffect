#include "BuilderCharacter.h"
#include "BuildSystemComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"

ABuilderCharacter::ABuilderCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
    SpringArm->SetupAttachment(GetRootComponent());
    SpringArm->TargetArmLength = 300.f;

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(SpringArm);

    BuildSystem = CreateDefaultSubobject<UBuildSystemComponent>(TEXT("BuildSystem"));
}

void ABuilderCharacter::BeginPlay()
{
    Super::BeginPlay();

    // Add Enhanced Input mapping context (UE 5.5+)
    if (APlayerController* PC = Cast<APlayerController>(Controller))
    {
        if (ULocalPlayer* LP = PC->GetLocalPlayer())
        {
            if (UEnhancedInputLocalPlayerSubsystem* Subsys = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LP))
            {
                if (IMC_Builder)
                {
                    Subsys->AddMappingContext(IMC_Builder, /*Priority*/0);
                }
            }
        }
    }
}

void ABuilderCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (IA_Primary)
        {
            EIC->BindAction(IA_Primary, ETriggerEvent::Started, this, &ABuilderCharacter::Input_Primary);
        }
    }
}

void ABuilderCharacter::Input_Primary()
{
    if (BuildSystem)
    {
        BuildSystem->TryPlace();
    }
}