

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PMMainMenuWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTMUTATIO_API UPMMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct();

	void InitializeVariables();

	void LoadTextures();

	void SetButtonTextures(
		class UButton* NewButton, 
		class UTexture2D* NTexture, 
		class UTexture2D* HTexture, 
		class UTexture2D* PTexture);

	UFUNCTION()
	void OnNewGameHovered();

	UFUNCTION()
	void OnHowToPlayHovered();

	UFUNCTION()
	void OnCreditsHovered();

	UFUNCTION()
	void OnNewGameUnhovered();

	UFUNCTION()
	void OnHowToPlayUnhovered();

	UFUNCTION()
	void OnCreditsUnhovered();

	UFUNCTION()
	void OnNewGamePressed();

	UFUNCTION()
	void OnHowToPlayPressed();

	UFUNCTION()
	void OnCreditsPressed();

public:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Canvas Panel")
	class UCanvasPanel* MenuCanvasPanel;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Size Box")
	class USizeBox* TitleSizeBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Vertical Box")
	class UVerticalBox* MenuVerticalBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Buttons")
	class UButton* NewGameButton;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Buttons")
	class UButton* HowToPlayButton;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Buttons")
	class UButton* CreditsButton;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* TitleText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "Images")
	class UTextBlock* TitleText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "Images")
	class UImage* ToFullScreenImage;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "Texts")
	class UTextBlock* NewGameText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* HowToPlayText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* CreditsText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidgetAnim), Category = "UI|Animations")
	class UWidgetAnimation* NewGameHoveredAnim;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidgetAnim), Category = "UI|Animations")
	class UWidgetAnimation* HowToPlayHoveredAnim;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidgetAnim), Category = "UI|Animations")
	class UWidgetAnimation* CreditsHoveredAnim;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidgetAnim), Category = "UI|Animations")
	class UWidgetAnimation* NewGameUnhoveredAnim;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidgetAnim), Category = "UI|Animations")
	class UWidgetAnimation* HowToPlayUnhoveredAnim;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidgetAnim), Category = "UI|Animations")
	class UWidgetAnimation* CreditsUnhoveredAnim;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Textures")
	class UTexture2D* NewGameNormalTexture;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Textures")
	class UTexture2D* NewGameHoveredTexture;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Textures")
	class UTexture2D* HowToPlayNormalTexture;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Textures")
	class UTexture2D* HowToPlayHoveredTexture;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Textures")
	class UTexture2D* CreditsNormalTexture;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Textures")
	class UTexture2D* CreditsHoveredTexture;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player Controller")
	class APMPlayerController* PC;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI|Widgets")
	TSubclassOf<class UUserWidget> HowToPlayWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI|Widgets")
	TSubclassOf<class UUserWidget> CreditsWidgetClass;
};
