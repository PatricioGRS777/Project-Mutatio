


#include "PMGameOverWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/Overlay.h"
#include "Components/VerticalBox.h"
#include "Components/Image.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/Texture2D.h"
#include "Animation/WidgetAnimation.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/GameModeBase.h"
#include "Core/PMGameMode.h"

void UPMGameOverWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (!GameOverCanvasPanel || !GameOverVerticalBox || !GameOverOverlay ||
        !GameOverContainerImage || !RestartLevelButton || !ExitMainMenuButton || 
        !RestartLevelText || !ExitMainMenuText)
    {
        UE_LOG(LogTemp, Warning, TEXT("UPMGameOverWidget::NativeConstruct() The components are not valid. Make sure to fill the widget with components."));
        return;
    }

    InitializeVariables();

    SetBackgroundMaterial(GameOverMaterial);

    SetButtonStyle(RestartLevelButton, NormalTexture, HoveredTexture, PressedTexture);

    SetButtonStyle(ExitMainMenuButton, NormalTexture, HoveredTexture, PressedTexture);

    SetContainerTexture(GameOverContainerTexture);

    GameOverText->SetText(FText::FromString(TEXT("GAME OVER")));

    RestartLevelText->SetText(FText::FromString(TEXT("Restart Level")));

    ExitMainMenuText->SetText(FText::FromString(TEXT("Exit Main Menu")));

    RestartLevelButton->OnHovered.AddUniqueDynamic(this, &UPMGameOverWidget::OnRestartLevelHovered);
    ExitMainMenuButton->OnHovered.AddUniqueDynamic(this, &UPMGameOverWidget::OnExitMenuHovered);
    RestartLevelButton->OnClicked.AddUniqueDynamic(this, &UPMGameOverWidget::OnRestartLevelPressed);
    ExitMainMenuButton->OnClicked.AddUniqueDynamic(this, &UPMGameOverWidget::OnExitMenuPressed);

}

void UPMGameOverWidget::InitializeVariables()
{
    // GameOverMaterial = LoadObject<UMaterialInterface>
    //     (nullptr, TEXT("/Game/Materials/Materials/Gameplay/Game_Over/M_GameOverBackground"));

    // if (!GameOverMaterial)
    // {
    //     UE_LOG(LogTemp, Error, TEXT("UPMGameOverWidget::InitializeVariables() GameOverMaterial is null."))
    //     return;
    // }

    GameOverMaterial = LoadObject<UMaterialInterface>
        (nullptr, TEXT("/Game/Materials/Materials/Gameplay/Game_Over/M_GameOverBackground"));

    if (!GameOverMaterial)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMGameOverWidget::InitializeVariables() GameOverMaterial is null."))
        return;
    }

    GameOverContainerTexture = LoadObject<UTexture2D>
        (nullptr, TEXT("/Game/Textures/Textures/UI/Gameplay/GameOver/T_GameOverContainer"));

    if (!GameOverContainerTexture)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMGameOverWidget::InitializeVariables() GameOverContainerImage is null."));
        return;
    }

    NormalTexture = LoadObject<UTexture2D>
        (nullptr, TEXT("/Game/Textures/Textures/UI/Gameplay/GameOver/T_GameOverNormalButton"));

    HoveredTexture = LoadObject<UTexture2D>
        (nullptr, TEXT("/Game/Textures/Textures/UI/Gameplay/GameOver/T_GameOverHoveredButton"));

    PressedTexture = LoadObject<UTexture2D>
        (nullptr, TEXT("/Game/Textures/Textures/UI/Gameplay/GameOver/T_GameOverPressedButton"));

    if (!NormalTexture || !HoveredTexture || !PressedTexture)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMGameOverWidget::InitializeVariables() Textures are not valid."));
        return;
    }
}

void UPMGameOverWidget::SetBackgroundMaterial(class UMaterialInterface* NewMaterial)
{
    if (!GameOverBackgroundImage || !NewMaterial)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMGameOverWidget::SetBackgroundMaterial() The components are not valid."))
        return;
    }

    GameOverMaterialDynamic = UMaterialInstanceDynamic::Create(NewMaterial, this);
    GameOverBackgroundImage->SetBrushFromMaterial(GameOverMaterialDynamic);
}

void UPMGameOverWidget::SetButtonStyle(
    UButton* NewButton, 
    UTexture2D* Normal, 
    UTexture2D* Hovered, 
    UTexture2D* Pressed)
{
    FButtonStyle ButtonStyle = NewButton->WidgetStyle;

    if (Normal)
    {
        FSlateBrush NormalBrush;
        NormalBrush.SetResourceObject(Normal);
        NormalBrush.ImageSize = FVector2D(Normal->GetSizeX(), Normal->GetSizeY());
        ButtonStyle.SetNormal(NormalBrush);
    }

    if (Hovered)
    {
        FSlateBrush HoveredBrush;
        HoveredBrush.SetResourceObject(Hovered);
        HoveredBrush.ImageSize = FVector2D(Hovered->GetSizeX(), Hovered->GetSizeY());
        ButtonStyle.SetHovered(HoveredBrush);
    }

    if (Pressed)
    {
        FSlateBrush PressedBrush;
        PressedBrush.SetResourceObject(Pressed);
        PressedBrush.ImageSize = FVector2D(Pressed->GetSizeX(), Pressed->GetSizeY());
        ButtonStyle.SetPressed(PressedBrush);
    }
    
    NewButton->SetStyle(ButtonStyle);
}

void UPMGameOverWidget::SetContainerTexture(UTexture2D* NewTexture)
{
    if (!GameOverContainerImage || !NewTexture)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMGameOverWidget::SetBackgroundImage() The components are not valid."));
        return;
    }

    FSlateBrush NewBrush;
    NewBrush.SetResourceObject(NewTexture);
    NewBrush.ImageSize = FVector2D(
        NewTexture->GetSizeX(),
        NewTexture->GetSizeY()
    );

    GameOverContainerImage->SetBrushFromTexture(NewTexture);;
}

void UPMGameOverWidget::UpdateGameOverScreen()
{
    if (!GameOverMaterialDynamic)
    {
        return;
    }

    const float AnimationDuration = 1.0f;

    AnimationTime += GetWorld()->GetDeltaSeconds();

    const float AnimationPhase = FMath::Clamp(
        AnimationTime / AnimationDuration,
        0.0f,
        1.0f
    );

    GameOverMaterialDynamic->SetScalarParameterValue(
        FName("AnimationTimeParam"),
        AnimationPhase
    );

    if (AnimationTime >= AnimationDuration)
    {
        AnimationTime = AnimationDuration;

        GameOverMaterialDynamic->SetScalarParameterValue(
            FName("AnimationTimeParam"),
            0.9999f
        );

        GetWorld()->GetTimerManager().ClearTimer(AnimationTimer);
    }
}

void UPMGameOverWidget::StartScreen()
{
}

void UPMGameOverWidget::OnRestartLevelHovered()
{
    PlayAnimation(RestartLevelAnim);
}

void UPMGameOverWidget::OnExitMenuHovered()
{
    PlayAnimation(ExitMainMenuAnim);
}

void UPMGameOverWidget::OnRestartLevelPressed()
{
    AGameModeBase* GameMode = Cast<AGameModeBase>(UGameplayStatics::GetGameMode(GetWorld()));

    if (!GameMode)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMGameOverWidget::OnRestartLevelPressed() GameMode is null."));
        return;
    }

    PMGameMode = Cast<APMGameMode>(GameMode);

    if (!PMGameMode)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMGameOverWidget::OnRestartLevelPressed() PMGameMode is null."));
        return;
    }

    PMGameMode->RestartLevel();
}

void UPMGameOverWidget::OnExitMenuPressed()
{
    UGameplayStatics::OpenLevel(GetWorld(), TEXT("L_MainMenu"));
}