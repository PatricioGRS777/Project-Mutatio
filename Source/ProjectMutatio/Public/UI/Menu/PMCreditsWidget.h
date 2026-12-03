

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PMCreditsWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTMUTATIO_API UPMCreditsWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;

	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	void SetTexture(class UImage* NewImage, class UTexture2D* NewTexture);

	void SetButtonTexture(class UButton* NewButton, class UTexture2D* NTexture, class UTexture2D* HTexture, class UTexture2D* PTexture);

	UFUNCTION()
	void OnEscapePressed();

public:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Canvas Panel")
	class UCanvasPanel* CreditsCanvasPanel;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Overlay")
	class UOverlay* CreditsOverlay;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Horizontal Box")
	class UHorizontalBox* CreditsHorizontalBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Vertical Box")
	class UVerticalBox* LeftVerticalbox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Vertical Box")
	class UVerticalbox* RightVerticalbox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Images")
	class UImage* CreditsBackgroundImage;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Textures")
	class UTexture2D* CreditsBackgroundTexture;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Textures")
	class UTexture2D* EscpNormalTexture;

	class UTexture2D* EscpHoveredTexture;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Buttons")
	class UButton* EscpButton;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* CreditsTitleText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* DirectorText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* ProgrammerText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* ArtText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* AudioComposerText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* DirectorDescText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* ProgrammerDescText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* ArtDescText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* AudioComposerDescText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* EscpText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI|Widgets")
	TSubclassOf<UUserWidget> MenuWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player Controller")
	class APMPlayerController* PC;

};
