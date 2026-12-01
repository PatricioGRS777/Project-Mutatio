#include "Actors/PMInteractionActor.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"

APMInteractionActor::APMInteractionActor()
{
    PrimaryActorTick.bCanEverTick = true;

    SceneComp = CreateDefaultSubobject<USceneComponent>(TEXT("Scene Component"));
    StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh Component"));

    RootComponent = SceneComp;

    StaticMeshComp->SetupAttachment(SceneComp);

    StaticMeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    StaticMeshComp->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Block);
    StaticMeshComp->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECR_Ignore);
}

void APMInteractionActor::BeginPlay()
{
    Super::BeginPlay();

}

void APMInteractionActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

}

void APMInteractionActor::InitializeVariables()
{
    
}

void APMInteractionActor::Interact(AActor* Interactor)
{

}