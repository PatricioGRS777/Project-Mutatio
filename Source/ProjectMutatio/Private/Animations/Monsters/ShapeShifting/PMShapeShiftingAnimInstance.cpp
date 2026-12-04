


#include "PMShapeShiftingAnimInstance.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

void UPMShapeShiftingAnimInstance::NativeInitializeAnimation()
{
    Super::NativeInitializeAnimation();
}

void UPMShapeShiftingAnimInstance::NativeBeginPlay()
{
    Super::NativeBeginPlay();
    
    InitializeVariables();
}

void UPMShapeShiftingAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
    Super::NativeUpdateAnimation(DeltaSeconds);

    UpdateAnimationProperties();
}

void UPMShapeShiftingAnimInstance::InitializeVariables()
{
    Super::InitializeVariables();

    OwnerActor = GetOwningActor();

    if (!OwnerActor)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMShapeShiftingAnimInstance::InitializeVariables() OwnerActor is null."))
        return;
    }

    OwnerCharacter = Cast<ACharacter>(OwnerActor);

    if (!OwnerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMShapeShiftingAnimInstance::InitializeVariables() OwnerCharacter is null."))
        return;
    }
}

void UPMShapeShiftingAnimInstance::UpdateAnimationProperties()
{
    Super::UpdateAnimationProperties();

    if (!OwnerActor)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMShapeShiftingAnimInstance::UpdateAnimationProperties() OwnerActor is null."));
        return;
    }

    if (!OwnerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMShapeShiftingAnimInstance::UpdateAnimationProperties() OwnerCharacter is null."))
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

    UE_LOG(LogTemp, Warning, TEXT("UPMShapeShiftingAnimInstance::UpdateAnimationProperties() CharacterDirection: %f | Speed: %f"), CharacterDirection, CharacterSpeed);
}

bool UPMShapeShiftingAnimInstance::IsMoving()
{
    if (!OwnerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMShapeShiftingAnimInstance::IsMoving() OwnerCharacter is null."));
        return false;
    }

    return CharacterSpeed > 0.0f;
}

bool UPMShapeShiftingAnimInstance::IsFalling()
{
    if (!OwnerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMShapeShiftingAnimInstance::IsFalling() OwnerCharacter is null."));
        return false;
    }

    if (!OwnerCharacter->GetCharacterMovement())
    {
        UE_LOG(LogTemp, Error, TEXT("UPMShapeShiftingAnimInstance::IsFalling() CharacterMovementComponent is null."));
        return false;
    }

    if (!OwnerCharacter->GetCharacterMovement()->IsFalling())
    {
        return false;
    }

    return true;
}