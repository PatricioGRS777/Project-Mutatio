


#include "PMGuardCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "AIController.h"
#include "ConstructorHelpers.h"
#include "TimerManager.h"

APMGuardCharacter::APMGuardCharacter()
{
    static ConstructorHelpers::FClassFinder<AAIController>
        GuardAICAsset(TEXT("/Game/Controllers/Humans/Guard/AIC_Guard"));

    if (!GuardAICAsset.Succeeded())
    {
        UE_LOG(LogTemp, Error, TEXT("APMGuardCharacter::APMGuardCharacter() AIController is null"));
        return;
    }

    AIControllerClass = GuardAICAsset.Class;

    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;


    static ConstructorHelpers::FObjectFinder<USkeletalMesh>
        SkeletalMeshAsset(TEXT("/Game/Meshes/Skeletal_Meshes/Characters/Humans/Guard/SKM_Guard"));

    if (!SkeletalMeshAsset.Succeeded())
    {
        UE_LOG(LogTemp, Error, TEXT("APMGuardCharacter::APMGuardCharacter() SkeletalMeshAsset is null."));
        return;
    }

    GetMesh()->SetSkeletalMesh(SkeletalMeshAsset.Object);

    static ConstructorHelpers::FClassFinder<UAnimInstance>
        GuardABPClass(TEXT("/Game/Animations/Animation_Blueprints/Characters/Humans/Guard/ABP_Guard"));

    if (!GuardABPClass.Succeeded())
    {
        UE_LOG(LogTemp, Error, TEXT("APMGuardCharacter::APMGuardCharacter() Animatiom Blueprint is null."));
        return;
    }

    GetMesh()->SetAnimInstanceClass(GuardABPClass.Class);

    GetCharacterMovement()->MaxWalkSpeed = 150.0f;
}

void APMGuardCharacter::BeginPlay()
{
    Super::BeginPlay();

}

void APMGuardCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

}
