// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Core/UI_TutoriaBase.h"
#include "UI_TutoriaSystem.generated.h"


class UScrollBox;
class UCheckBox;
class UButton;
class USlider;
class UImage;
class UTextBlock;
class UMediaPlayer;
class UUI_TutoriaSlot;
class UWidgetAnimation;
class UUI_TutoriaList;
class UMediaSoundComponent;
class UComboBoxString;

enum class ETutoriaType
{
	FULL_SCREEN,
	WINDOW,
	MAX
};

UCLASS()
class SIMPLETUTORIA_API UUI_TutoriaSystem : public UUI_TutoriaBase
{
	GENERATED_BODY()

	UPROPERTY(meta = (BindWidget))
	UCheckBox *ScreenButton;

	UPROPERTY(meta = (BindWidget))
	UButton* ReplayButton;

	UPROPERTY(meta = (BindWidget))
	UButton* NestButton;

	UPROPERTY(meta = (BindWidget))
	UButton* PreviousButton;

	UPROPERTY(meta = (BindWidget))
	UCheckBox *SuspendButton;

	UPROPERTY(meta = (BindWidget))
	UCheckBox *VolumeButton;

	UPROPERTY(meta = (BindWidget))
	UButton* PauseButton;

	UPROPERTY(meta = (BindWidget))
	USlider* MovieProgress;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* VolumeValue;

	UPROPERTY(meta = (BindWidget))
	USlider* VolumeProgress;

	UPROPERTY(meta = (BindWidget))
	UImage*  PauseImage;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* PlayTimeText;

	UPROPERTY(meta = (BindWidget))
	UUI_TutoriaList* TutoriaLis;

	UPROPERTY()
	UMediaSoundComponent *MediaSoundComponent;

	UPROPERTY(meta = (BindWidget))
	UComboBoxString *ComboPlaySpeed;

	UPROPERTY(meta = (BindWidget))
	UComboBoxString *ComboResolution;
public:
	UUI_TutoriaSystem(const FObjectInitializer& ObjectInitializer);

	ETutoriaType TutoriaType;

	//载入视频播放
	UPROPERTY(EditAnywhere, Category = UI)
	UMediaPlayer* MediaPlayer;

	UPROPERTY(EditAnywhere, Category = UI)
	TSubclassOf<UUI_TutoriaSlot> TutoriaSlotClass;
public:

	void SetTutoriaType(ETutoriaType InTutoriaType);

	void PlayMedia(const FString &URL,const FTimespan &InTime);
protected:
	virtual void NativeConstruct() override;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);
protected:
	//初始化视频资源
	UFUNCTION()
	void InitMadia();

	UFUNCTION()
	void ChangedValue(float InValue);

	UFUNCTION()
	void ChangedVolumeValue(float InValue);

	UFUNCTION()
	void PlaySpeed(FString SelectedItem, ESelectInfo::Type SelectionType);

	UFUNCTION()
	void Resolution(FString SelectedItem, ESelectInfo::Type SelectionType);

	UFUNCTION()
	void ClickedCheckBox(bool ClickedWidget);

	UFUNCTION()
	void ClickedCheckBoxVolume(bool ClickedWidget);

	UFUNCTION()
	void ClickedCheckBoxScreen(bool ClickedWidget);

	UFUNCTION()
	void ActivationMovie();

	UFUNCTION()
	void Previous();

	UFUNCTION()
	void Next();

	UFUNCTION()
	bool Play(const FString &InPath);

	UFUNCTION()
	void Replay();

	UFUNCTION()
	void Pause();

	UFUNCTION()
	void FinshPlayMovie();

	UFUNCTION()
	void MouseCaptureBegin();

	UFUNCTION()
	void MouseCaptureEnd();

protected:
	UPROPERTY()
	UWidgetAnimation* OpenBarAnimation;

	UPROPERTY()
	UWidgetAnimation* CloseBarAnimation;

	float MouseMoveCount;
	bool bMouseMoveFinsh;
};
