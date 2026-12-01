

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Data/PMUserInterfaceTypes.h"
#include "PMPlayerController.generated.h"

/**
 * The PlayerController serves as the communication bridge between a human player and the character object.
 * It is responsible for receiving input from the player and translating it into actions for the character to perform.
 */
UCLASS()
class PROJECTMUTATIO_API APMPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	
	// Constructor of the PlayerController, wich is initialized when the game starts
	APMPlayerController();

	virtual void BeginPlay() override;

	virtual void OnPossess(APawn* InPawn) override;

	virtual void Tick(float DeltaTime) override;

	virtual void SetupInputComponent() override;

	void InitializeVariables();

	void OpenUserInterface(EUInterfaceType InterfaceType, TSubclassOf<UUserWidget> WidgetClass);

	void CloseAllInterfaces();

	void UIManagement(APawn* PossessedPawn);

	void GameOver();

	// Movement functions for the player character
	void MoveForward(float Value);
	void MoveRight(float Value);

	void SneakPressed();
	void SneakReleased();

	// Aim and vacuum functions for the player character
	void Aim();
	void StopAim();
	void VacuumOn();
	void VacuumOff();

    void UpdateAimRotation(float DeltaTime);

	// Interaction
	void Interact();

	void PulsePressed();

	void PulseReleased();

public:

	// The player character controlled by this PlayerController
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player Character")
	class APMPlayerCharacter* PlayerCharacter;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player Character")
    class UCharacterMovementComponent* CharacterMovementComp;
	
	// The player character controlled by this PlayerController
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player Character")
	class UPMSoulVacuumComponent* SoulVacuumComp;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character States")
	bool bSneak;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character States")
	bool bIsAiming = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character States")
	bool bVacuuming = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character States")
	bool bApplyPulse = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TMap<EUInterfaceType, UUserWidget*> InterfaceWidgets;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	EUInterfaceType ActiveInterfaceType = EUInterfaceType::EUIT_None;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	bool bIsInUI = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	class UPMMainMenuWidget* MenuWidget;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	class UPMHUDWidget* HUDWidget;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	class UPMGameOverWidget* GameOverWidget;
 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<class UPMMainMenuWidget> MenuWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<class UPMHUDWidget> HUDWidgetClass;	

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UUserWidget> GameOverWidgetClass;


};
