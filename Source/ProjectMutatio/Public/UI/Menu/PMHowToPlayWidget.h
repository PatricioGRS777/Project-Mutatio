

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PMHowToPlayWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTMUTATIO_API UPMHowToPlayWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;

	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	void SetTexture(class UImage* NewImage, class UTexture2D* NewTexture);

	void SetButtonTexture(
		class UButton* NewButton, 
		class UTexture2D* NTexture, 
		class UTexture2D* HTexture, 
		class UTexture2D* PTexture);

	UFUNCTION()
	void OnEscapePressed();

public:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Canvas Panel")
	class UCanvasPanel* HTPCanvasPanel;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Overlay")
	class UOverlay* HTPOverlay;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Horizontal Box")
	class UHorizontalBox* HTPHorizontalBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Vertical Box")
	class UVerticalBox* LeftVerticalbox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Vertical Box")
	class UVerticalbox* RightVerticalbox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Images")
	class UImage* HTPBackgroundImage;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Textures")
	class UTexture2D* HTPBackgroundTexture;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Textures")
	class UTexture2D* EscpNormalTexture;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Textures")
	class UTexture2D* EscpHoveredTexture;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Buttons")
	class UButton* EscpButton;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* HTPTitleText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* MoveText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* CrouchText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* InteractText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* AimText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* VacuumText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* MoveDescText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* CrouchDescText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* InteractDescText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* AimDescText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* VacuumDescText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* EscpText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI|Widgets")
	TSubclassOf<UUserWidget> MenuWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player Controller")
	class APMPlayerController* PC;
	
};
