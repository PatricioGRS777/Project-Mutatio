


#include "PMPlayerCharacterAnimInstance.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "PlayerController/PMPlayerController.h"
#include "Kismet/GameplayStatics.h"

UPMPlayerCharacterAnimInstance::UPMPlayerCharacterAnimInstance(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    UE_LOG(LogTemp, Warning, TEXT("UPMPlayerCharacterAnimInstance::UPMPlayerCharacterAnimInstance() AnimInstance initialized successfully"));

}

void UPMPlayerCharacterAnimInstance::NativeInitializeAnimation()
{
    Super::NativeInitializeAnimation();

    UpdateAnimationProperties();
}

void UPMPlayerCharacterAnimInstance::NativeBeginPlay()
{
    Super::NativeBeginPlay();

    InitializeVariables();
}

void UPMPlayerCharacterAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
    Super::NativeUpdateAnimation(DeltaSeconds);

}

void UPMPlayerCharacterAnimInstance::InitializeVariables()
{
    OwnerActor = GetOwningActor();

    if (!OwnerActor)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMPlayerCharacterAnimInstance::InitializeVariables() OwnerActor is null."))
        return;
    }

    OwnerCharacter = Cast<ACharacter>(OwnerActor);

    if (!OwnerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMPlayerCharacterAnimInstance::InitializeVariables() OwnerCharacter is null."))
        return;
    }

    PlayerController = Cast<APMPlayerController>(
        UGameplayStatics::GetPlayerController(GetWorld(), 0));

    if (!PlayerController)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMPlayerCharacterAnimInstance::InitializeVariables() PlayerController is null."))
        return;
    }
}

void UPMPlayerCharacterAnimInstance::UpdateAnimationProperties()
{
    if (!OwnerActor)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMPlayerCharacterAnimInstance::UpdateAnimationProperties() OwnerActor is null."));
        return;
    }

    if (!OwnerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMPlayerCharacterAnimInstance::UpdateAnimationProperties() OwnerCharacter is null."))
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

    UE_LOG(LogTemp, Warning, TEXT("UPMPlayerCharacterAnimInstance::UpdateAnimationProperties() CharacterDirection: %f | Speed: %f"), CharacterDirection, CharacterSpeed);
}

bool UPMPlayerCharacterAnimInstance::IsMoving() 
{
    if (!OwnerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMPlayerCharacterAnimInstance::IsMoving() OwnerCharacter is null."));
        return false;
    }

    return CharacterSpeed > 0.0f;
}

bool UPMPlayerCharacterAnimInstance::IsFalling() 
{
    if (!OwnerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMPlayerCharacterAnimInstance::IsFalling() OwnerCharacter is null."));
        return false;
    }

    if (!OwnerCharacter->GetCharacterMovement())
    {
        UE_LOG(LogTemp, Error, TEXT("UPMPlayerCharacterAnimInstance::IsFalling() CharacterMovementComponent is null."));
        return false;
    }

    if (!OwnerCharacter->GetCharacterMovement()->IsFalling())
    {
        return false;
    }

    return true;
}

bool UPMPlayerCharacterAnimInstance::IsAiming()
{
    if (!PlayerController)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMPlayerCharacterAnimInstance::IsAiming() PlayerController is null."));
        return false;
    }

    return PlayerController->bIsAiming;
}