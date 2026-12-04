


#include "PMGuardAnimInstance.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

void UPMGuardAnimInstance::NativeInitializeAnimation()
{
    Super::NativeInitializeAnimation();

    UE_LOG(LogTemp, Warning, TEXT("UPMGuardAnimInstance::NativeInitializeAnimation() AnimInstance initialized succesfully."));
}

void UPMGuardAnimInstance::NativeBeginPlay()
{
    Super::NativeBeginPlay();
    
    InitializeVariables();
}

void UPMGuardAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
    Super::NativeUpdateAnimation(DeltaSeconds);

    UpdateAnimationProperties();
}

void UPMGuardAnimInstance::InitializeVariables()
{
    Super::InitializeVariables();

    OwnerActor = GetOwningActor();

    if (!OwnerActor)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMGuardAnimInstance::InitializeVariables() OwnerActor is null."))
        return;
    }

    OwnerCharacter = Cast<ACharacter>(OwnerActor);

    if (!OwnerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMGuardAnimInstance::InitializeVariables() OwnerCharacter is null."))
        return;
    }
}

void UPMGuardAnimInstance::UpdateAnimationProperties()
{
    Super::UpdateAnimationProperties();

    if (!OwnerActor)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMGuardAnimInstance::UpdateAnimationProperties() OwnerActor is null."));
        return;
    }

    if (!OwnerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMGuardAnimInstance::UpdateAnimationProperties() OwnerCharacter is null."))
        return;
    }

    FVector Velocity = OwnerCharacter->GetVelocity();

    // Get character speed
    CharacterSpeed = Velocity.Size();

    // Transform the speed in the world to the character's local coordinates
    FVector LocalVelocity = OwnerCharacter->GetActorTransform().InverseTransformVectorNoScale(Velocity);

    // Take the direction angle
    float DirectionAngle = FMath::RadiansToDegrees(
        FMath::Atan2(LocalVelocity.Y, LocalVelocity.X));

    // Create a boundary between 0° and 180°
    CharacterDirection = FMath::Clamp(90.0f + DirectionAngle, 0.0f, 180.0f);

    UE_LOG(LogTemp, Warning, TEXT("UPMGuardAnimInstance::UpdateAnimationProperties() CharacterDirection: %f | Speed: %f"), CharacterDirection, CharacterSpeed);
}

bool UPMGuardAnimInstance::IsMoving()
{
    if (!OwnerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMGuardAnimInstance::IsMoving() OwnerCharacter is null."));
        return false;
    }

    return CharacterSpeed > 0.0f;
}

bool UPMGuardAnimInstance::IsFalling()
{
    if (!OwnerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMGuardAnimInstance::IsFalling() OwnerCharacter is null."));
        return false;
    }

    if (!OwnerCharacter->GetCharacterMovement())
    {
        UE_LOG(LogTemp, Error, TEXT("UPMGuardAnimInstance::IsFalling() CharacterMovementComponent is null."));
        return false;
    }

    if (!OwnerCharacter->GetCharacterMovement()->IsFalling())
    {
        return false;
    }

    return true;
}