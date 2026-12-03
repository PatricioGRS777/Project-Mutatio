


#include "PMPlayerController.h"
#include "Characters/Humans/PlayerCharacter/PMPlayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/PMSoulVacuumComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "GameFramework/SpringArmComponent.h"
#include "UI/Menu/PMMainMenuWidget.h"
#include "UI/Gameplay/PMHUDWidget.h"
#include "UI/Gameplay/PMGameOverWidget.h"
#include "Core/PMGameInstance.h"
#include "Systems/PMAudioSubsystem.h"

APMPlayerController::APMPlayerController()
{
    UE_LOG(LogTemp, Warning, TEXT("APMPlayerController::APMPlayerController() PlayerController initialized successfully."));

    static ConstructorHelpers::FClassFinder<UUserWidget>
        MenuWidgetAsset(TEXT("/Game/UI/Main_Menu/WBP_MainMenu"));

    if (!MenuWidgetAsset.Succeeded())
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::APMPlayerController() MenuWidgetAsset is null."));
        return; 
    }

    MenuWidgetClass = MenuWidgetAsset.Class;

    static ConstructorHelpers::FClassFinder<UUserWidget>
        HUDWidgetAsset(TEXT("/Game/UI/Gameplay/WBP_HUD"));

    if (!HUDWidgetAsset.Succeeded())
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::APMPlayerController() HUDWidgetAsset is null."));
        return;
    }

    HUDWidgetClass = HUDWidgetAsset.Class;

    static ConstructorHelpers::FClassFinder<UUserWidget>
        GameOverWidgetAsset(TEXT("/Game/UI/Gameplay/WBP_GameOver"));

    if (!GameOverWidgetAsset.Succeeded())
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::APMPlayerController() GameOverWidgetAsset is null."));
        return;
    }

    GameOverWidgetClass = GameOverWidgetAsset.Class;
}

void APMPlayerController::BeginPlay()
{
    Super::BeginPlay();

    InitializeVariables();

    if (GetWorld())
    {
        if (UGameInstance* GameInstance = GetWorld()->GetGameInstance())
        {
            UPMAudioSubsystem* AudioSubsystem = GameInstance->GetSubsystem<UPMAudioSubsystem>();

            if (AudioSubsystem)
            {
                AudioSubsystem->PlayMusic(AudioSubsystem->MainThemeSound, 1.0f);
            }
        }
    }
}

void APMPlayerController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    UIManagement(InPawn);
}

void APMPlayerController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    UE_LOG(LogTemp, Warning, TEXT("APMPlayerController::Tick() CaptureProgress: %s"), bApplyPulse? TEXT("TRUE") : TEXT("FALSE"));

}

void APMPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    if (!InputComponent)
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::SetupInputComponent() InputComponent is null."));
        return;
    }

    InputComponent->BindAxis("MoveForward", this, &APMPlayerController::MoveForward);
    InputComponent->BindAxis("MoveRight", this, &APMPlayerController::MoveRight);

    // Bind Actions
    // Sneak
    InputComponent->BindAction("Sneak", IE_Pressed, this, &APMPlayerController::SneakPressed);
    InputComponent->BindAction("Sneak", IE_Released, this, &APMPlayerController::SneakReleased);

    // Aim and vacuum bind actions
    InputComponent->BindAction("Aim", IE_Pressed, this, &APMPlayerController::Aim);
    InputComponent->BindAction("StopAim", IE_Released, this, &APMPlayerController::StopAim);
    InputComponent->BindAction("VacuumOn", IE_Pressed, this, &APMPlayerController::VacuumOn);
    InputComponent->BindAction("VacuumOff", IE_Released, this, &APMPlayerController::VacuumOff);

    //Interact
    InputComponent->BindAction("Interact", IE_Pressed, this, &APMPlayerController::Interact);

    // Suction pulse
    InputComponent->BindAction("SuctionPulse", IE_Repeat, this, &APMPlayerController::PulsePressed);
    InputComponent->BindAction("SuctionPulse", IE_Released, this, &APMPlayerController::PulseReleased);

}

void APMPlayerController::InitializeVariables()
{
    APawn* ControlledPawn = GetPawn();

    if (!ControlledPawn)
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::InitializeVariables() ControlledPawn is null."));
        return;
    }

    PlayerCharacter = Cast<APMPlayerCharacter>(ControlledPawn);

    if (!PlayerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::InitializeVariables() PlayerCharacter is null."));
        return;
    }

    SoulVacuumComp = Cast<UPMSoulVacuumComponent>(PlayerCharacter->GetComponentByClass(UPMSoulVacuumComponent::StaticClass()));
    if (!SoulVacuumComp)
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::InitializeVariables() SoulVacuumComp is null."));
        return;
    }
}

void APMPlayerController::OpenUserInterface(EUInterfaceType InterfaceType, TSubclassOf<UUserWidget> WidgetClass)
{
 if (InterfaceType == EUInterfaceType::EUIT_None)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("OpenUserInterface: Invalid InterfaceType."));
        return;
    }

    UUserWidget* Widget = nullptr;

    if (UUserWidget** Found = InterfaceWidgets.Find(InterfaceType))
    {
        Widget = *Found;
    }
    else
    {
        if (!WidgetClass)
        {
            UE_LOG(LogTemp, Error,
                TEXT("OpenUserInterface: WidgetClass is null."));
            return;
        }

        Widget = CreateWidget<UUserWidget>(this, WidgetClass);

        if (!Widget)
        {
            UE_LOG(LogTemp, Error,
                TEXT("OpenUserInterface: Failed to create Widget."));
            return;
        }

        InterfaceWidgets.Add(InterfaceType, Widget);
    }

    CloseAllInterfaces();

    if (!Widget->IsInViewport())
    {
        Widget->AddToViewport(1000);
    }

    Widget->SetVisibility(ESlateVisibility::Visible);

    ActiveInterfaceType = InterfaceType;
    bIsInUI = true;

    if (InterfaceType == EUInterfaceType::EUIT_Menu ||
        InterfaceType == EUInterfaceType::EUIT_GameOver ||
        InterfaceType == EUInterfaceType::EUIT_HowToPlay ||
        InterfaceType == EUInterfaceType::EUIT_Credits)
    {
        FInputModeUIOnly InputMode;

        InputMode.SetWidgetToFocus(Widget->TakeWidget());
        InputMode.SetLockMouseToViewportBehavior(
            EMouseLockMode::DoNotLock
        );

        SetInputMode(InputMode);

        bShowMouseCursor = true;
    }
    else
    {
        SetInputMode(FInputModeGameOnly());

        bShowMouseCursor = false;
    }

    if (InterfaceType == EUInterfaceType::EUIT_HUD)
    {
        HUDWidget = Cast<UPMHUDWidget>(Widget);
    }
    else if (InterfaceType == EUInterfaceType::EUIT_Menu)
    {
        MenuWidget = Cast<UPMMainMenuWidget>(Widget);
    }
    else if (InterfaceType == EUInterfaceType::EUIT_GameOver)
    {
        GameOverWidget = Cast<UPMGameOverWidget>(Widget);
    }
}

void APMPlayerController::CloseAllInterfaces()
{
    for (auto& Pair : InterfaceWidgets)
    {
        UUserWidget* Widget = Pair.Value;

        if (!IsValid(Widget))
        {
            continue;
        }

        Widget->SetVisibility(ESlateVisibility::Collapsed);
    }

    bIsInUI = false;

    ActiveInterfaceType = EUInterfaceType::EUIT_None;

    SetInputMode(FInputModeGameOnly());

    bShowMouseCursor = false;
}

void APMPlayerController::GameOver()
{

}

void APMPlayerController::MoveForward(float Value)
{
    if (!PlayerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::MoveForward() PlayerCharacter is null."));
        return;
    }

    FRotator SpringArmRot = PlayerCharacter->SpringArmComp->GetComponentRotation();
    FRotator CharacterRot = PlayerCharacter->GetActorRotation();

    const FRotator YawRotation(0.0f, UKismetMathLibrary::NormalizedDeltaRotator(SpringArmRot, CharacterRot).Yaw, 0.0f);

    const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

    PlayerCharacter->MoveForward(ForwardDirection, Value);
}

void APMPlayerController::MoveRight(float Value)
{
    if (!PlayerCharacter)
    {
        UE_LOG(LogTemp, Warning, TEXT("APMPlayerController::MoveLeft() PlayerCharacter is null."))
        return;
    }

    FRotator SpringArmRot = PlayerCharacter->SpringArmComp->GetComponentRotation();
    FRotator CharacterRot = PlayerCharacter->GetActorRotation();

    const FRotator YawRotation(0.0f, UKismetMathLibrary::NormalizedDeltaRotator(SpringArmRot, CharacterRot).Yaw, 0.0f);

    const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

    PlayerCharacter->MoveRight(RightDirection, Value);
}

void APMPlayerController::SneakPressed()
{
    if (!PlayerCharacter)
    {
        return;
    }

    if (!PlayerCharacter->GetCharacterMovement())
    {
        return;
    }

    bSneak = true;

    PlayerCharacter->GetCharacterMovement()->MaxWalkSpeed = 150.0f;
}

void APMPlayerController::SneakReleased()
{
    if (!PlayerCharacter)
    {
        return;
    }

    if (!PlayerCharacter->GetCharacterMovement())
    {
        return;
    }

    bSneak = false;

    PlayerCharacter->GetCharacterMovement()->MaxWalkSpeed = 350.0f;
}

void APMPlayerController::UpdateAimRotation(float DeltaTime)
{
    if (!PlayerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::UpdateAimRotation() PlayerCharacter is null."));
        return;
    }

    if (!SoulVacuumComp)
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::UpdateAimRotation() SoulVacuumComp is null."));
        return;
    }

    SoulVacuumComp->UpdateAimRotation(DeltaTime);
}

void APMPlayerController::Aim()
{
    if (!PlayerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::Aim() PlayerCharacter is null."));
        return;
    }

    CharacterMovementComp = PlayerCharacter->GetCharacterMovement();

    if (!CharacterMovementComp)
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::Aim() CharacterMovementComp is null."));
        return;
    }

    bIsAiming = true;

    CharacterMovementComp->MaxWalkSpeed = 150.0f;

    CharacterMovementComp->bOrientRotationToMovement = false;

    bShowMouseCursor = true;

    FInputModeGameOnly InputMode;
    SetInputMode(InputMode);
}

void APMPlayerController::StopAim()
{
    if (!PlayerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::StopAim() PlayerCharacter is null."));
        return;
    }

    CharacterMovementComp = PlayerCharacter->GetCharacterMovement();

    if (!CharacterMovementComp)
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::StopAim() CharacterMovementComp is null."));
        return;
    }

    bIsAiming = false;

    CharacterMovementComp->MaxWalkSpeed = 350.0f;

    CharacterMovementComp->bOrientRotationToMovement = true;

    bShowMouseCursor = false;

    FInputModeGameOnly InputMode;

    SetInputMode(InputMode);
}

void APMPlayerController::VacuumOn()
{
    UE_LOG(LogTemp, Warning, TEXT("APMPlayerController::VacuumOn() Vacuum: On."));

    if (!PlayerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::UpdateAimRotation() PlayerCharacter is null."));
        return;
    }

    if (!SoulVacuumComp)
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::UpdateAimRotation() SoulVacuumComp is null."));
        return;
    }

    bVacuuming = true;

    if (bIsAiming && bVacuuming)
    {
        if (GetWorld())
        {
            if (UGameInstance* GameInstance = GetWorld()->GetGameInstance())
            {
                UPMAudioSubsystem* AudioSubsystem = GameInstance->GetSubsystem<UPMAudioSubsystem>();

                if (AudioSubsystem)
                {
                    AudioSubsystem->PlaySFX(AudioSubsystem->VacuumSound, 1.0f);
                }
            }
        }
    }
}

void APMPlayerController::VacuumOff()
{
    UE_LOG(LogTemp, Warning, TEXT("APMPlayerController::VacuumOff() Vacuum: Off."));
    
    bVacuuming = false;

    if (!bIsAiming || !bVacuuming)
    {
        if (GetWorld())
        {
            if (UGameInstance* GameInstance = GetWorld()->GetGameInstance())
            {
                UPMAudioSubsystem* AudioSubsystem = GameInstance->GetSubsystem<UPMAudioSubsystem>();

                if (AudioSubsystem)
                {
                    AudioSubsystem->StopSFX(AudioSubsystem->VacuumSound);
                }
            }
        }
    }
}

void APMPlayerController::Interact(){
    if(!PlayerCharacter){
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::Interact() PlayerCharacter is null."));
        return;
    }
    PlayerCharacter->Interact();
}

void APMPlayerController::PulsePressed()
{
    if (!PlayerCharacter)
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::SuctionPulse() PlayerCharacter is null."));
        return;
    }

    if (!SoulVacuumComp)
    {
        UE_LOG(LogTemp, Error, TEXT("APMPlayerController::SuctionPulse() SoulVacuumComp is null."));
        return;
    }

    bApplyPulse = true;

    SoulVacuumComp->ApplyPulse();

}

void APMPlayerController::PulseReleased()
{
    bApplyPulse = false;
}

void APMPlayerController::UIManagement(APawn* PossessedPawn)
{
    FString CurrentLevel = GetWorld()->GetMapName();

    CurrentLevel.RemoveFromStart(GetWorld()->StreamingLevelsPrefix);

    if (CurrentLevel == TEXT("L_MainMenu"))
    {
        OpenUserInterface(EUInterfaceType::EUIT_Menu, MenuWidgetClass);
    }
    else if (CurrentLevel == TEXT("L_Museum"))
    {
        // if (!HUDWidgetClass)
        // {
        //     UE_LOG(LogTemp, Error, TEXT("APMPlayerController::UIManagement() MenuWidgetClass is null."));
        //     return;
        // }

        // UPMHUDWidget* HUDWidget = CreateWidget<UPMHUDWidget>(this, HUDWidgetClass);

        // HUDWidget->InitializeVariables(PossessedPawn);

        // HUDWidget->AddToViewport(99);

        OpenUserInterface(EUInterfaceType::EUIT_HUD, HUDWidgetClass);

        if (!HUDWidget)
        {
            UE_LOG(LogTemp, Error, TEXT("APMPlayerController::UIManagement() HUDWidget is null."));
            return;
        }
        
        HUDWidget->InitializeVariables(PossessedPawn);
    }
}