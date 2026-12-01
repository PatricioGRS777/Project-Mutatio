


#include "PMGameMode.h"
#include "PlayerController/PMPlayerController.h"
#include "Characters/Monsters/ShapeShifting/PMShapeShiftingCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"
#include "UI/Gameplay/PMGameOverWidget.h"
#include "Data/PMUserInterfaceTypes.h"
#include "UI/Gameplay/PMGameOverWidget.h"

APMGameMode::APMGameMode()
{
    UE_LOG(LogTemp, Warning, TEXT("APMGameMode::APMGameMode() GameMode initialized successfully."));

    InitializeGame();

    InitializeVariables();
}


void APMGameMode::InitializeGame()
{
    static ConstructorHelpers::FClassFinder<APawn> PlayerCharacterBPClass(TEXT("/Game/Characters/Humans/Prototype_Character/BP_PlayerCharacter"));

    if (!PlayerCharacterBPClass.Succeeded())
    {
        UE_LOG(LogTemp, Error, TEXT("APMGameMode::APMGameMode() Failed to find PlayerCharacter Blueprint class."));
    }

    // Integrate the PlayerControlle into the GameMode, allowing the player to control the character
    PlayerControllerClass = APMPlayerController::StaticClass();
    DefaultPawnClass = PlayerCharacterBPClass.Class;

}

void APMGameMode::InitializeVariables()
{
    static ConstructorHelpers::FClassFinder<UUserWidget>
        GameModeWidgetAsset(TEXT("/Game/UI/Gameplay/WBP_GameOver"));

    if (!GameModeWidgetAsset.Succeeded())
    {
        UE_LOG(LogTemp, Error, TEXT("APMGameMode::InitializeVariables() GameModeWidgetClass is null."));
        return;
    }

    GameOverWidgetClass = GameModeWidgetAsset.Class;
}

void APMGameMode::BeginPlay()
{
    Super::BeginPlay();

    MonsterToCapture();
}

void APMGameMode::MonsterToCapture()
{
    if (UWorld* World = GetWorld())
    {
        for (TActorIterator<APMShapeShiftingCharacter> It(World); It; ++It)
        {
            TotalMonsterCount++;
        }
    }

    UE_LOG(LogTemp, Warning, TEXT("APMGameMode::MonsterToCapture() %i"), TotalMonsterCount);

}

void APMGameMode::GameOver()
{
    UE_LOG(LogTemp, Error, TEXT("APMGameMode::GameOver() Game Over."));

    APMPlayerController* PC = Cast<APMPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));

    if (!PC)
    {
        return;
    }

    PC->OpenUserInterface(EUInterfaceType::EUIT_GameOver, GameOverWidgetClass);
}


void APMGameMode::RestartLevel()
{    
    if (!GetWorld())
    {
        UE_LOG(LogTemp, Error, TEXT("APMGameMode::RestartLevel() UWorld is null."));
        return;
    }

    FString CurrentLevelName = UGameplayStatics::GetCurrentLevelName(
        GetWorld(), 
        true
    );

    if (CurrentLevelName.IsEmpty())
    {
        UE_LOG(LogTemp, Error, TEXT("APMGameMode::RestartLevel() Level name is empty."));
        return;
    }

    UGameplayStatics::OpenLevel(
        GetWorld(),
        FName(*CurrentLevelName)
    );


}

void APMGameMode::Victory()
{
    if (CapturedMonstersCount >= TotalMonsterCount)
    {
        UE_LOG(LogTemp, Warning, TEXT("APMGameMode::Victory() Victory."));  
    }
}

void APMGameMode::ExitMainMenu()
{

}