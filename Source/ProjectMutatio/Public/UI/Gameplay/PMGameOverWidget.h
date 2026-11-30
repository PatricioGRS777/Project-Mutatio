

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PMGameOverWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTMUTATIO_API UPMGameOverWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;

	virtual void InitializeVariables();

	void SetBackgroundMaterial(class UMaterialInterface* NewMaterial);

	void SetButtonStyle(
		class UButton* NewButton, 
		class UTexture2D* Normal, 
		class UTexture2D* Hovered, 
		class UTexture2D* Pressed);

	void SetContainerTexture(class UTexture2D* NewTexture);

	void StartScreen();

	void UpdateGameOverScreen();

	UFUNCTION()
	void OnRestartLevelHovered();

	UFUNCTION()
	void OnExitMenuHovered();

	UFUNCTION()
	void OnRestartLevelPressed();

	UFUNCTION()
	void OnExitMenuPressed();

public:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|CanvasPanel")
	class UCanvasPanel* GameOverCanvasPanel;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Vertical Box")
	class UVerticalBox* GameOverVerticalBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Overlay")
	class UOverlay* GameOverOverlay;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Images")
	class UImage* GameOverBackgroundImage;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Images")
	class UImage* GameOverContainerImage;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Buttons")
	class UButton* RestartLevelButton;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Buttons")
	class UButton* ExitMainMenuButton;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* GameOverText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* RestartLevelText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget), Category = "UI|Texts")
	class UTextBlock* ExitMainMenuText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Materials")
	class UMaterialInterface* GameOverMaterial;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Materials")
	class UMaterialInstanceDynamic* GameOverMaterialDynamic;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Textures")
	class UTexture2D* GameOverContainerTexture;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Textures")
	class UTexture2D* NormalTexture;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Textures")
	class UTexture2D* HoveredTexture;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Textures")
	class UTexture2D* PressedTexture;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidgetAnim), Category = "UI|Widget Animation")
	class UWidgetAnimation* RestartLevelAnim;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidgetAnim), Category = "UI|Widget Animation")
	class UWidgetAnimation* ExitMainMenuAnim;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Timer")
	FTimerHandle AnimationTimer;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Timer")
	float AnimationTime = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game Mode")
	class APMGameMode* PMGameMode;
	
};
