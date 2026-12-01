#pragma once

#include "Actors/PMInteractionActor.h"
#include "Interfaces/PMInteractionInterface.h"
#include "Data/PMDoorRequeriment.h"
#include "Data/PMDoorStates.h"
#include "PMDoorActor.generated.h"

UCLASS()
class PROJECTMUTATIO_API APMDoorActor : public APMInteractionActor
{
    GENERATED_BODY()

public:

    APMDoorActor();

    virtual void BeginPlay() override;

    virtual void Tick(float DeltaTime) override;

    virtual void InitializeVariables() override;

    bool CanOpen() const;

    bool CheckPlayerKey(const FName& KeyID) const;

    bool CheckVictoryCondition(const FName& VictoryID) const;

    virtual void Interact_Implementation(AActor* Interactor) override;

    void OpenDoor();
    void CloseDoor();
    void ToggleDoor();

public:

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Componenet")
    class UStaticMeshComponent* DoorMeshComp;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Componenet")
    class USceneComponent* HingeSceneComp;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door|Settings")
    EDoorRequerimentType DoorRequerimentType = EDoorRequerimentType::EDR_None;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door|Settings")
    EDoorStates DoorState = EDoorStates::EDS_Closed;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door|Settings")
    FName RequiredKeyID;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door|Settings")
    FName RequiredVictoryID;

    FRotator CloseRotation;
    FRotator OpenRotation;
    FRotator ReverseOpenRotation;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door|Settings")
    float OpenSpeed = 8.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door|Settings")
    bool bIsFacingRight = false;

};
