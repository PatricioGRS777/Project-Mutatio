


#include "PMBaseAnimInstance.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "PlayerController/PMPlayerController.h"
#include "Kismet/GameplayStatics.h"


UPMBaseAnimInstance::UPMBaseAnimInstance(const FObjectInitializer& ObjectInitializer)
{
    UE_LOG(LogTemp, Warning, TEXT("UPMBaseAnimInstance::UPMBaseAnimInstance() AnimInstance initialized successfully."));
}

void UPMBaseAnimInstance::NativeInitializeAnimation()
{
    Super::NativeInitializeAnimation();

    InitializeVariables();
}

void UPMBaseAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
    Super::NativeUpdateAnimation(DeltaSeconds);

    UpdateAnimationProperties();
}

void UPMBaseAnimInstance::NativeBeginPlay()
{
    Super::NativeBeginPlay();

}

void UPMBaseAnimInstance::InitializeVariables()
{

}

void UPMBaseAnimInstance::UpdateAnimationProperties()
{

}

bool UPMBaseAnimInstance::IsMoving()
{
    return false;
}

bool UPMBaseAnimInstance::IsFalling()
{
    return false;
}

bool UPMBaseAnimInstance::IsAiming()
{
    return false;
}