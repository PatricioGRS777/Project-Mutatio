#include "Components/PMInteractionComponent.h"
#include "PMInteractionInterface.h"
#include "Actors/PMDoorActor.h"

UPMInteractionComponent::UPMInteractionComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

bool UPMInteractionComponent::IsFacingRight(AActor* Interactor, AActor* TargetActor) const
{
    if (!Interactor || !TargetActor)
    {
        return false;
    }

    FVector TargetForward = TargetActor->GetActorForwardVector();
    FVector DirectionToMe = (
    Interactor->GetActorLocation() -
    TargetActor->GetActorLocation()
).GetSafeNormal();

    float DotProduct = FVector::DotProduct(TargetForward, DirectionToMe);

    return DotProduct > 0.0f;
}

void UPMInteractionComponent::Interact()
{
    AActor* OwningActor = GetOwner();

    if (!OwningActor)
    {
        return;
    }

    FVector StartLocation = OwningActor->GetActorLocation();

    FVector EndLocation = StartLocation + (OwningActor->GetActorForwardVector() * 200.0f);

    FHitResult HitResult;

    FCollisionQueryParams QueryParams;

    QueryParams.AddIgnoredActor(OwningActor);

    const bool bHit = GetWorld()->LineTraceSingleByChannel(
        HitResult,
        StartLocation,
        EndLocation,
        ECC_Visibility,
        QueryParams
    );

    if (bHit)
    {
        AActor* HitActor = HitResult.GetActor();

        if (HitActor && HitActor->GetClass()->ImplementsInterface(UPMInteractionInterface::StaticClass()))
        {
            UE_LOG(LogTemp, Warning, TEXT("Interact function called"));

            DoorActor = Cast<APMDoorActor>(HitActor);

            if (DoorActor)
            {
                DoorActor->bIsFacingRight = IsFacingRight(OwningActor, DoorActor);
            }

            IPMInteractionInterface::Execute_Interact(HitActor, OwningActor);
        }
    }


}
