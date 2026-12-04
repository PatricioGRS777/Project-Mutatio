#include "Actors/PMDoorActor.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Core/PMGameInstance.h"
#include "Systems/PMAudioSubsystem.h"
#include "ConstructorHelpers.h"
#include "TimerManager.h"

APMDoorActor::APMDoorActor()
{
    PrimaryActorTick.bCanEverTick = true;

    HingeSceneComp = CreateDefaultSubobject<USceneComponent>(TEXT("Hinge Scene Component"));
    DoorMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Door Mesh Component"));

    HingeSceneComp->SetupAttachment(SceneComp);
    DoorMeshComp->SetupAttachment(HingeSceneComp);

    InitializeVariables();

    HingeSceneComp->SetRelativeLocation(FVector(1230.0f, 720.0f, 0.0f));

    DoorMeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    DoorMeshComp->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Block);
    DoorMeshComp->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECR_Ignore);

    DoorMeshComp->SetRelativeRotation(FRotator(0.0f, 90.0f, 0.0f));
    DoorMeshComp->SetRelativeLocation(FVector(70.0f, 0.0f, 135.0f));
}

void APMDoorActor::BeginPlay()
{
    Super::BeginPlay();

    CloseRotation = HingeSceneComp->RelativeRotation;

    OpenRotation = CloseRotation + FRotator(0.0f, 90.0f, 0.0f);

    ReverseOpenRotation = CloseRotation + FRotator(0.0f, -90.0f, 0.0f);
}

void APMDoorActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    FRotator TargetRotation;

    switch (DoorState)
    {
        case EDoorStates::EDS_Opening:

            TargetRotation = bIsFacingRight
                ? OpenRotation
                : ReverseOpenRotation;

            break;

        case EDoorStates::EDS_Closing:

            TargetRotation = CloseRotation;
            break;

        default:
            return;
    }

    FRotator NewRotation = FMath::RInterpTo(
        HingeSceneComp->RelativeRotation,
        TargetRotation,
        DeltaTime,
        2.0f
    );

    HingeSceneComp->SetRelativeRotation(NewRotation);

    if (NewRotation.Equals(TargetRotation, 0.1f))
    {
        HingeSceneComp->SetRelativeRotation(TargetRotation);

        DoorState = (DoorState == EDoorStates::EDS_Opening)
            ? EDoorStates::EDS_Open
            : EDoorStates::EDS_Closed;
    }
}

void APMDoorActor::InitializeVariables()
{
    Super::InitializeVariables();

    static ConstructorHelpers::FObjectFinder<UStaticMesh>
        StaticMeshAsset(TEXT("/Game/Meshes/Static_Meshes/Environment/SM_Environment_SM_DoorFrame"));

    if (!StaticMeshAsset.Succeeded())
    {
        UE_LOG(LogTemp, Warning, TEXT("APMDoorActor::InitializeVariables() StaticMeshAsset is null."));
        return;
    }

    StaticMeshComp->SetStaticMesh(StaticMeshAsset.Object);

    static ConstructorHelpers::FObjectFinder<UStaticMesh>
        DoorMeshAsset(TEXT("/Game/Meshes/Static_Meshes/Environment/SM_Door01"));

    if (!DoorMeshAsset.Succeeded())
    {
        UE_LOG(LogTemp, Warning, TEXT("APMDoorActor::InitializeVariables() StaticMeshAsset is null."));
        return;
    }

    DoorMeshComp->SetStaticMesh(DoorMeshAsset.Object);

}

bool APMDoorActor::CanOpen() const
{
    switch (DoorRequerimentType)
    {
        case EDoorRequerimentType::EDR_None :
            return true;
            break;

        case EDoorRequerimentType::EDR_Key :
            return CheckPlayerKey(RequiredKeyID);
            break;

        case EDoorRequerimentType::EDR_Victory :
            return CheckVictoryCondition(RequiredVictoryID);
            break;

        default:
            return false;
            break;
    }
}

bool APMDoorActor::CheckPlayerKey(const FName& KeyID) const
{
    return false;
}

bool APMDoorActor::CheckVictoryCondition(const FName& VictoryID) const
{
    return false;
}

void APMDoorActor::Interact_Implementation(AActor* Interactor)
{
    Super::Interact(Interactor);

    switch (DoorState)
    {
        case EDoorStates::EDS_Closed:

            if (CanOpen())
            {
                ToggleDoor();
            }

            break;

        case EDoorStates::EDS_Open:

            ToggleDoor();
            break;

        default:
            break;
    }

}

void APMDoorActor::OpenDoor()
{
    DoorState = EDoorStates::EDS_Opening;
    
    if (GetWorld())
    {
        if (UGameInstance* GameInstance = GetWorld()->GetGameInstance())
        {
            UPMAudioSubsystem* AudioSubsystem = GameInstance->GetSubsystem<UPMAudioSubsystem>();

            if (AudioSubsystem)
            {
                AudioSubsystem->PlaySFX(AudioSubsystem->OpeningDoorSound, 1.0f);
            }
        }
    }
}

void APMDoorActor::CloseDoor()
{
    DoorState = EDoorStates::EDS_Closing;

    if (GetWorld())
    {
        if (UGameInstance* GameInstance = GetWorld()->GetGameInstance())
        {
            UPMAudioSubsystem* AudioSubsystem = GameInstance->GetSubsystem<UPMAudioSubsystem>();

            if (AudioSubsystem)
            {
                AudioSubsystem->PlaySFX(AudioSubsystem->ClosingDoorSound, 1.0f);
            }
        }
    }
}

void APMDoorActor::ToggleDoor()
{
    switch (DoorState)
    {
        case EDoorStates::EDS_Closed:
            OpenDoor();
            break;

        case EDoorStates::EDS_Open:
            CloseDoor();
            break;

        default:
            break;
    }
}