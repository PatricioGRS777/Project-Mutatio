


#include "PMCreditsWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/HorizontalBox.h"
#include "Components/VerticalBox.h"
#include "Components/Image.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Engine/Texture2D.h"
#include "PlayerController/PMPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"


void UPMCreditsWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (!CreditsCanvasPanel || !CreditsOverlay || !CreditsHorizontalBox ||
        !LeftVerticalbox || !RightVerticalbox || !CreditsBackgroundImage ||
        !EscpButton || !CreditsTitleText || !DirectorText || 
        !ProgrammerText || !ArtText || !AudioComposerText || 
        !DirectorDescText || !ProgrammerDescText || !ArtDescText || 
        !AudioComposerDescText || !EscpText)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMCreditsWidget::NativeConstruct() The components are not valid. Make sure to fill the widget with components."));

    }

    bIsFocusable = true;

    CreditsBackgroundTexture = LoadObject<UTexture2D>
        (nullptr, TEXT("/Game/Textures/Textures/UI/Main_Menu/T_MenuBackground"));

    if (!CreditsBackgroundTexture)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMCreditsWidget::NativeConstruct() CreditsBackgroundTexture is null."));
        return;
    }

    EscpNormalTexture = LoadObject<UTexture2D>
        (nullptr, TEXT("/Game/Textures/Textures/UI/Main_Menu/T_EscapeNormalButton"));

    EscpHoveredTexture = LoadObject<UTexture2D>
        (nullptr, TEXT("/Game/Textures/Textures/UI/Main_Menu/T_EscapeHoveredButton"));

    if (!EscpNormalTexture || !EscpHoveredTexture)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMCreditsWidget::NativeConstruct() Esccape textures are null."));
        return; 
    }

    SetTexture(CreditsBackgroundImage, CreditsBackgroundTexture);

    SetButtonTexture(EscpButton, EscpNormalTexture, EscpHoveredTexture, EscpHoveredTexture);

    CreditsTitleText->SetText(FText::FromString("Credits:"));
    DirectorText->SetText(FText::FromString("Director:"));
    ProgrammerText->SetText(FText::FromString("Programmer:"));
    ArtText->SetText(FText::FromString("Art Direction and 3D Modelling"));
    AudioComposerText->SetText(FText::FromString("Audio Composer"));

    DirectorDescText->SetText(FText::FromString("Paleolith:"));
    ProgrammerDescText->SetText(FText::FromString("Paleolith:"));
    ArtDescText->SetText(FText::FromString("Mathraw and Mauii"));
    AudioComposerDescText->SetText(FText::FromString("Vlad Lakusta"));

    EscpText->SetText(FText::FromString(TEXT("Escape")));

    EscpButton->OnClicked.AddUniqueDynamic(this, &UPMCreditsWidget::OnEscapePressed);
}

FReply UPMCreditsWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
    if (InKeyEvent.GetKey() == EKeys::Escape)
    {
        OnEscapePressed();

        return FReply::Handled();
    }

    return FReply::Unhandled();
}

void UPMCreditsWidget::SetTexture(UImage* NewImage, UTexture2D* NewTexture)
{
    if (!NewImage || !NewImage)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMCreditsWidget::SetTexture() The components are not valid."));
        return;
    }

    FSlateBrush NewBrush;

    NewBrush.SetResourceObject(NewTexture);
    NewBrush.ImageSize = FVector2D(
        NewTexture->GetSizeX(),
        NewTexture->GetSizeY()
    );

    NewImage->SetBrushFromTexture(NewTexture);
}

void UPMCreditsWidget::SetButtonTexture(
    UButton* NewButton, 
    UTexture2D* NTexture, 
    UTexture2D* HTexture, 
    UTexture2D* PTexture)
{
    if (!NewButton || !NTexture || !HTexture || !PTexture)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMCreditsWidget::SetButtonTexture() The components are not valid."));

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

void UPMCreditsWidget::OnEscapePressed()
{
    PC = Cast<APMPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));

    if (!PC)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMCreditsWidget::OpenMainMenu() The components are not valid."));
        return;
    }

    PC->OpenUserInterface(EUInterfaceType::EUIT_Menu, MenuWidgetClass);
}