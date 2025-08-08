#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BuilderCharacter.generated.h"

class UBuildSystemComponent;
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;

UCLASS()
class DOPPLEREFFECT_API ABuilderCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ABuilderCharacter();

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    UPROPERTY(VisibleAnywhere)
    USpringArmComponent* SpringArm;

    UPROPERTY(VisibleAnywhere)
    UCameraComponent* Camera;

public:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    UBuildSystemComponent* BuildSystem;

    UFUNCTION()
    void Input_Primary();

    /** Enhanced Input assets (assign in BP) */
    UPROPERTY(EditDefaultsOnly, Category="Input")
    TObjectPtr<UInputMappingContext> IMC_Builder;

    UPROPERTY(EditDefaultsOnly, Category="Input")
    TObjectPtr<UInputAction> IA_Primary;
};