


#include "PMMainMenuWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/SizeBox.h"
#include "Components/Overlay.h"
#include "Components/VerticalBox.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Engine/Texture2D.h"
#include "Kismet/GameplayStatics.h"
#include "PlayerController/PMPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

void UPMMainMenuWidget::NativeConstruct()
{
    if (!MenuCanvasPanel || !TitleSizeBox || !MenuVerticalBox ||
        !NewGameButton || !HowToPlayButton || !CreditsButton ||
        !NewGameText || !HowToPlayText || !CreditsText ||
        !TitleText ||  !NewGameText || !HowToPlayText || 
        !CreditsText)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMMainMenuWidget::NativeConstruct() The components are not valid. Make sure to add the components inside the widget."));
        return;
    }

    InitializeVariables();

    LoadTextures();

    SetButtonTextures(NewGameButton, NewGameNormalTexture, NewGameHoveredTexture, NewGameHoveredTexture);

    SetButtonTextures(HowToPlayButton, HowToPlayNormalTexture, HowToPlayHoveredTexture, HowToPlayHoveredTexture);

    SetButtonTextures(CreditsButton, CreditsNormalTexture, CreditsHoveredTexture, CreditsHoveredTexture);


    TitleText->SetText(FText::FromString(TEXT("Project T.N.K")));
    NewGameText->SetText(FText::FromString(TEXT("New Game")));
    HowToPlayText->SetText(FText::FromString(TEXT("How to Play")));
    CreditsText->SetText(FText::FromString(TEXT("Credits")));

    NewGameButton->OnHovered.AddUniqueDynamic(this, &UPMMainMenuWidget::OnNewGameHovered);
    NewGameButton->OnUnhovered.AddUniqueDynamic(this, &UPMMainMenuWidget::OnNewGameUnhovered);
    NewGameButton->OnClicked.AddUniqueDynamic(this, &UPMMainMenuWidget::OnNewGamePressed);

    HowToPlayButton->OnHovered.AddUniqueDynamic(this, &UPMMainMenuWidget::OnHowToPlayHovered);
    HowToPlayButton->OnUnhovered.AddUniqueDynamic(this, &UPMMainMenuWidget::OnHowToPlayUnhovered);
    HowToPlayButton->OnClicked.AddUniqueDynamic(this, &UPMMainMenuWidget::OnHowToPlayPressed);

    CreditsButton->OnHovered.AddUniqueDynamic(this, &UPMMainMenuWidget::OnCreditsHovered);
    CreditsButton->OnUnhovered.AddUniqueDynamic(this, &UPMMainMenuWidget::OnCreditsUnhovered);
    CreditsButton->OnClicked.AddUniqueDynamic(this, &UPMMainMenuWidget::OnCreditsPressed);
}

void UPMMainMenuWidget::InitializeVariables()
{
    PC = Cast<APMPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));

    if (!PC)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMMainMenuWidget::InitializeVariables() PlayerController is null."));
 
    }

    if (!HowToPlayWidgetClass || !CreditsWidgetClass)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMMainMenuWidget::InitializeVariables() Widgets are null."));
        return;
    }
}

void UPMMainMenuWidget::LoadTextures()
{
    NewGameNormalTexture = LoadObject<UTexture2D>
        (nullptr, TEXT("/Game/Textures/Textures/UI/Main_Menu/T_NewGameNormalButton"));

    NewGameHoveredTexture = LoadObject<UTexture2D>
        (nullptr, TEXT("/Game/Textures/Textures/UI/Main_Menu/T_NewGameHoveredButton"));

    HowToPlayNormalTexture = LoadObject<UTexture2D>
        (nullptr, TEXT("/Game/Textures/Textures/UI/Main_Menu/T_HowToPlayNormalButton"));

    HowToPlayHoveredTexture = LoadObject<UTexture2D>
        (nullptr, TEXT("/Game/Textures/Textures/UI/Main_Menu/T_HowToPlayHoveredButton"));

    CreditsNormalTexture = LoadObject<UTexture2D>
        (nullptr, TEXT("/Game/Textures/Textures/UI/Main_Menu/T_CreditsNormalButton"));

    CreditsHoveredTexture = LoadObject<UTexture2D>
        (nullptr, TEXT("/Game/Textures/Textures/UI/Main_Menu/T_CreditsHoveredButton"));

    if (!NewGameNormalTexture || !NewGameHoveredTexture || !HowToPlayNormalTexture ||
        !HowToPlayHoveredTexture || !CreditsNormalTexture || !CreditsHoveredTexture)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMMainMenuWidget::LoadTextures() The textures are null."));
        return;
    }
}

void UPMMainMenuWidget::SetButtonTextures(
    class UButton* NewButton, 
    class UTexture2D* NTexture, 
    class UTexture2D* HTexture, 
    class UTexture2D* PTexture)
{
    if (!NewButton || !NTexture || !HTexture || !PTexture)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMMainMenuWidget::SetButtonTextures() The components are not valid-"));
        return;
    }

    FButtonStyle ButtonStyle = NewButton->WidgetStyle;

    FSlateBrush NormalBrush;

    NormalBrush.SetResourceObject(NTexture);
    NormalBrush.ImageSize = FVector2D(
        NTexture->GetSizeX(),
        NTexture->GetSizeY()
    );

    ButtonStyle.SetNormal(NormalBrush);

    FSlateBrush HoveredBrush;
    HoveredBrush.SetResourceObject(HTexture);
    HoveredBrush.ImageSize = FVector2D(
        HTexture->GetSizeX(), 
        HTexture->GetSizeY()
    );

    ButtonStyle.SetHovered(HoveredBrush);

    FSlateBrush PressedBrush;
    PressedBrush.SetResourceObject(PTexture);
    PressedBrush.ImageSize = FVector2D(
        PTexture->GetSizeX(),
        PTexture->GetSizeY()
    );

    ButtonStyle.SetPressed(PressedBrush);

    NewButton->SetStyle(ButtonStyle);
}

void UPMMainMenuWidget::OnNewGameHovered()
{
    PlayAnimation(NewGameHoveredAnim);
}

void UPMMainMenuWidget::OnHowToPlayHovered()
{
    PlayAnimation(HowToPlayHoveredAnim);
}

void UPMMainMenuWidget::OnCreditsHovered()
{
    PlayAnimation(CreditsHoveredAnim);
}

void UPMMainMenuWidget::OnNewGameUnhovered()
{
    PlayAnimation(NewGameUnhoveredAnim);
}

void UPMMainMenuWidget::OnHowToPlayUnhovered()
{
    PlayAnimation(HowToPlayUnhoveredAnim);
}

void UPMMainMenuWidget::OnCreditsUnhovered()
{
    PlayAnimation(CreditsUnhoveredAnim);
}

void UPMMainMenuWidget::OnNewGamePressed()
{
    UE_LOG(LogTemp, Warning, TEXT("UPMMainMenuWidget::OnNewGamePressed() New Game."));

    UGameplayStatics::OpenLevel(GetWorld(), FName("L_Museum"));
}

void UPMMainMenuWidget::OnHowToPlayPressed()
{
    UE_LOG(LogTemp, Warning, TEXT("UPMMainMenuWidget::OnHowToPlayPressed() How to Play."));

    if (!PC)
    {
        UE_LOG(LogTemp, Warning, TEXT("UPMMainMenuWidget::OnHowToPlayPressed() How to Play."));
        return;
    }

    if (!HowToPlayWidgetClass)
    {
        UE_LOG(LogTemp, Warning, TEXT("UPMMainMenuWidget::OnHowToPlayPressed() HowToPlayWidgetClass is null."));
        return;
    }

    PC->OpenUserInterface(EUInterfaceType::EUIT_HowToPlay, HowToPlayWidgetClass);
}

void UPMMainMenuWidget::OnCreditsPressed()
{
    UE_LOG(LogTemp, Warning, TEXT("UPMMainMenuWidget::OnCreditsPressed() Credits."));

    if (!PC)
    {
        UE_LOG(LogTemp, Warning, TEXT("UPMMainMenuWidget::OnCreditsPressed() How to Play."));
        return;
    }

    if (!CreditsWidgetClass)
    {
        UE_LOG(LogTemp, Warning, TEXT("UPMMainMenuWidget::OnHowToPlayPressed() CreditsWidgetClass is null."));
        return;
    }

    PC->OpenUserInterface(EUInterfaceType::EUIT_Credits, CreditsWidgetClass);

}