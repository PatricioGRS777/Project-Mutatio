#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/PMInteractionInterface.h"
#include "PMInteractionActor.generated.h"

UCLASS()
class PROJECTMUTATIO_API APMInteractionActor : public AActor,
    public IPMInteractionInterface
{
    GENERATED_BODY()

public:

    APMInteractionActor();

    virtual void BeginPlay() override;

    virtual void Tick(float DeltaTime) override;

    virtual void InitializeVariables();

    virtual void Interact(AActor* Interactor);

public:

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class USceneComponent* SceneComp;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class UStaticMeshComponent* StaticMeshComp;


};
