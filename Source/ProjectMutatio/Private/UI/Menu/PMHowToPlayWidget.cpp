


#include "PMHowToPlayWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/HorizontalBox.h"
#include "Components/Overlay.h"
#include "Components/Image.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Engine/Texture2D.h"
#include "PlayerController/PMPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

void UPMHowToPlayWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (!HTPCanvasPanel || !HTPOverlay || !HTPHorizontalBox ||
        !LeftVerticalbox || !RightVerticalbox || !HTPBackgroundImage ||
        !EscpButton ||!HTPTitleText || !MoveText || 
        !CrouchText || !InteractText || !AimText || 
        !VacuumText || !MoveDescText || !CrouchDescText || 
        !InteractDescText || !AimDescText || !VacuumDescText ||
        !EscpText)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMHowToPlayWidget::NativeConstruct() The components are not valid. Make sure to fill the widget with components."));
        return;
    }

    bIsFocusable = true;

    HTPBackgroundTexture = LoadObject<UTexture2D>
        (nullptr, TEXT("/Game/Textures/Textures/UI/Main_Menu/T_MenuBackground"));

    if (!HTPBackgroundTexture)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMHowToPlayWidget::NativeConstruct() HTPBackgroundTexture is null."));
        return;
    }

    EscpNormalTexture = LoadObject<UTexture2D>
        (nullptr, TEXT("/Game/Textures/Textures/UI/Main_Menu/T_EscapeNormalButton"));

    EscpHoveredTexture = LoadObject<UTexture2D>
        (nullptr, TEXT("/Game/Textures/Textures/UI/Main_Menu/T_EscapeHoveredButton"));

    if (!EscpNormalTexture || !EscpHoveredTexture)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMHowToPlayWidget::NativeConstruct() Esccape textures are null."));
        return; 
    }

    SetTexture(HTPBackgroundImage, HTPBackgroundTexture);

    SetButtonTexture(EscpButton, EscpNormalTexture, EscpHoveredTexture, EscpHoveredTexture);

    HTPTitleText->SetText(FText::FromString(TEXT("How to Play")));
    MoveText->SetText(FText::FromString(TEXT("Move")));
    CrouchText->SetText(FText::FromString(TEXT("Crouch")));
    InteractText->SetText(FText::FromString(TEXT("E")));
    AimText->SetText(FText::FromString(TEXT("Aim")));
    VacuumText->SetText(FText::FromString(TEXT("Vacuum")));

    MoveDescText->SetText(FText::FromString(TEXT("W, A, S, D")));
    CrouchDescText->SetText(FText::FromString(TEXT("C")));
    InteractDescText->SetText(FText::FromString(TEXT("E")));
    AimDescText->SetText(FText::FromString(TEXT("Right Clic")));
    VacuumDescText->SetText(FText::FromString(TEXT("Right Clic + Left Clic")));
    EscpText->SetText(FText::FromString(TEXT("Escape")));

    EscpButton->OnClicked.AddUniqueDynamic(this, &UPMHowToPlayWidget::OnEscapePressed);
}

FReply UPMHowToPlayWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
    if (InKeyEvent.GetKey() == EKeys::Escape)
    {
        OnEscapePressed();

        return FReply::Handled();
    }

    return FReply::Unhandled();
}

void UPMHowToPlayWidget::SetTexture(UImage* NewImage, UTexture2D* NewTexture)
{
    if (!NewImage || !NewImage)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMHowToPlayWidget::SetTexture() The components are not valid."));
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

void UPMHowToPlayWidget::SetButtonTexture(
    UButton* NewButton, 
    UTexture2D* NTexture, 
    UTexture2D* HTexture, 
    UTexture2D* PTexture)
{
    if (!NewButton || !NTexture || !HTexture || !PTexture)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMHowToPlay::SetButtonTexture() The components are not valid."));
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

void UPMHowToPlayWidget::OnEscapePressed()
{
    PC = Cast<APMPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));

    if (!PC)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMCreditsWidget::OpenMainMenu() The components are not valid."));
        return;
    }

    PC->OpenUserInterface(EUInterfaceType::EUIT_Menu, MenuWidgetClass);
}