// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UMG/BaseWidget.h"
#include "WComprehensiveTest.generated.h"

/**
 * 
 */
UCLASS()
class XHYJY_API UWComprehensiveTest : public UBaseWidget
{
	GENERATED_BODY()


protected:
	void InitTroubles();

	UFUNCTION()
	void InitQuestions();

	UFUNCTION()
	void ClickedButtonA();
	UFUNCTION()
	void ClickedButtonB();
	UFUNCTION()
	void ClickedButtonC();
	UFUNCTION()
	void ClickedButtonD();
	UFUNCTION()
	void ClickedButtonExplaination();
	UFUNCTION()
	void ClickedButtonNext();
	UFUNCTION()
	void ClickedExplainShow();
	UFUNCTION()
	void ClikedBack();
	UFUNCTION()
	void ClikedQuesShow();
	
	void CheckSelectRight(UTextBlock* CurButton, EAnswer ButtonType, UImage* Image);
	
	void ButtonToWhite();
	
	void ShowNextQue();

	UFUNCTION()
	void CreateBook();

	void PlanScanSound();
	
	void PlayEndingSound();

public:
	virtual void InitWidget() override;
	
protected:
	UPROPERTY(meta=(BindWidget))
	UBaseWidget* WBP_PersonTitle;
	UPROPERTY(meta=(BindWidget))
	UBaseWidget* WBP_Timing;
	UPROPERTY(meta=(BindWidget))
	UBaseWidget* WBP_States;
	
	UPROPERTY(meta=(BindWidget))
	UBorder* Border_BG;
	UPROPERTY(meta=(BindWidget))
	UHorizontalBox* HorizontalBox_Troubles;
	UPROPERTY(meta=(BindWidget))
	UImage* Image_Scan;
	UPROPERTY(meta=(BindWidget))
	UButton* Button_Troubles;

	UPROPERTY(Transient, meta=(BindWidgetAnim))
	UWidgetAnimation* QuestionShow;
	UPROPERTY(Transient, meta=(BindWidgetAnim))
	UWidgetAnimation* ExplainationShow;
	
	UPROPERTY(meta=(BindWidget))
	UTextBlock* TextBlock_TestTitle;
	UPROPERTY(meta=(BindWidget))
	UButton* Button_A;
	UPROPERTY(meta=(BindWidget))
	UTextBlock* TextBlock_A;
	UPROPERTY(meta=(BindWidget))
	UImage* Image_A;
	UPROPERTY(meta=(BindWidget))
	UButton* Button_B;
	UPROPERTY(meta=(BindWidget))
	UTextBlock* TextBlock_B;
	UPROPERTY(meta=(BindWidget))
	UImage* Image_B;
	UPROPERTY(meta=(BindWidget))
	UButton* Button_C;
	UPROPERTY(meta=(BindWidget))
	UTextBlock* TextBlock_C;
	UPROPERTY(meta=(BindWidget))
	UImage* Image_C;
	UPROPERTY(meta=(BindWidget))
	UButton* Button_D;
	UPROPERTY(meta=(BindWidget))
	UTextBlock* TextBlock_D;
	UPROPERTY(meta=(BindWidget))
	UImage* Image_D;
	
	UPROPERTY(meta=(BindWidget))
	UCanvasPanel* CanvasPanel_explaination;
	UPROPERTY(meta=(BindWidget))
	UCanvasPanel* CanvasPanel_Ques;
	UPROPERTY(meta=(BindWidget))
	UTextBlock* TextBlock_RightAnswer;
	UPROPERTY(meta=(BindWidget))
	UTextBlock* TextBlock_Explainations;
	
	UPROPERTY(meta=(BindWidget))
	UHorizontalBox* HorizontalBox_hintnext;
	UPROPERTY(meta=(BindWidget))
	UButton* Button_explanation;
	UPROPERTY(meta=(BindWidget))
	UButton* Button_Next;
	UPROPERTY(meta=(BindWidget))
	UButton* Button_Next1;
	UPROPERTY(meta=(BindWidget))
	UButton* Button_back;

	UPROPERTY(meta=(BindWidget))
	UHorizontalBox* Hint;
	int32 QuesNum = 0;
	
	bool bButtonAble = true;
	bool bQuestionTransitionInProgress = false;
	
};
