// Fill out your copyright notice in the Description page of Project Settings.


#include "UMG/WComprehensiveTest.h"
#include "Kismet/GameplayStatics.h"
#include "TcpSocket/VDSocket.h"


void UWComprehensiveTest::InitWidget()
{
	Super::InitWidget();
	ErrorNums = 3;
		
	WBP_PersonTitle->InitWidget();
	WBP_Timing->InitWidget();
	UIManager->OnUpdateProgress.Broadcast();
	WBP_States->InitWidget();

	Button_Troubles->OnClicked.AddDynamic(this, &UWComprehensiveTest::InitQuestions);
	Button_A->OnClicked.AddDynamic(this, &UWComprehensiveTest::ClickedButtonA);
	Button_B->OnClicked.AddDynamic(this, &UWComprehensiveTest::ClickedButtonB);
	Button_C->OnClicked.AddDynamic(this, &UWComprehensiveTest::ClickedButtonC);
	Button_D->OnClicked.AddDynamic(this, &UWComprehensiveTest::ClickedButtonD);
	Button_explanation->OnClicked.AddDynamic(this,&UWComprehensiveTest::ClickedButtonExplaination);
	Button_Next->OnClicked.AddDynamic(this,&UWComprehensiveTest::ClickedButtonNext);
	Button_back->OnClicked.AddDynamic(this,&UWComprehensiveTest::ClikedBack);
	Button_Next1->OnClicked.AddDynamic(this,&UWComprehensiveTest::ClickedButtonNext);
	
	PlanScanSound();
	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle,this, &UWComprehensiveTest::InitTroubles,2.0f,false);
	
}

void UWComprehensiveTest::InitTroubles()
{
	Border_BG->SetBrushFromTexture(ResourceManager->TestWarning);
	HorizontalBox_Troubles->SetVisibility(ESlateVisibility::Collapsed);
	Image_Scan->SetVisibility(ESlateVisibility::Collapsed);
	Button_Troubles->SetVisibility(ESlateVisibility::Visible);
	HorizontalBox_hintnext->SetVisibility(ESlateVisibility::Collapsed);
	CanvasPanel_explaination->SetVisibility(ESlateVisibility::Collapsed);
	Image_A->SetVisibility(ESlateVisibility::Hidden);
	Image_B->SetVisibility(ESlateVisibility::Hidden);
	Image_C->SetVisibility(ESlateVisibility::Hidden);
	Image_D->SetVisibility(ESlateVisibility::Hidden);
	
}

void UWComprehensiveTest::InitQuestions()
{
	ButtonToWhite();
	if(Button_Troubles->GetVisibility() != ESlateVisibility::Collapsed)
	{
		Button_Troubles->SetVisibility(ESlateVisibility::Collapsed);
	}
	TextBlock_TestTitle->SetText(FText::FromString(UIManager->TestsAry[QuesNum].TestTitle));
	TextBlock_A->SetText(FText::FromString(UIManager->TestsAry[QuesNum].AnswerA));
	TextBlock_B->SetText(FText::FromString(UIManager->TestsAry[QuesNum].AnswerB));
	TextBlock_C->SetText(FText::FromString(UIManager->TestsAry[QuesNum].AnswerC));
	TextBlock_D->SetText(FText::FromString(UIManager->TestsAry[QuesNum].AnswerD));
	//答案解析
	CanvasPanel_explaination->SetVisibility(ESlateVisibility::Hidden);
	HorizontalBox_hintnext->SetVisibility(ESlateVisibility::Collapsed);
	
	switch (UIManager->TestsAry[QuesNum].RightAnswer)
	{
	case EAnswer::EA_A:
		TextBlock_RightAnswer->SetText(FText::FromString(UIManager->TestsAry[QuesNum].AnswerA));
		break;
	case EAnswer::EA_B:
		TextBlock_RightAnswer->SetText(FText::FromString(UIManager->TestsAry[QuesNum].AnswerB));
		break;
	case EAnswer::EA_C:
		TextBlock_RightAnswer->SetText(FText::FromString(UIManager->TestsAry[QuesNum].AnswerC));
		break;
	case EAnswer::EA_D:
		TextBlock_RightAnswer->SetText(FText::FromString(UIManager->TestsAry[QuesNum].AnswerD));
		break;
	default:
		break;
	}
	
	TextBlock_Explainations->SetText(FText::FromString(UIManager->TestsAry[QuesNum].AnswerExplanation));
	PlayAnimation(QuestionShow);
}

void UWComprehensiveTest::ClickedButtonA()
{
	CheckSelectRight(TextBlock_A,EAnswer::EA_A,Image_A);
	
}

void UWComprehensiveTest::ClickedButtonB()
{
	CheckSelectRight(TextBlock_B,EAnswer::EA_B,Image_B);
}

void UWComprehensiveTest::ClickedButtonC()
{
	CheckSelectRight(TextBlock_C,EAnswer::EA_C,Image_C);
}

void UWComprehensiveTest::ClickedButtonD()
{
	CheckSelectRight(TextBlock_D,EAnswer::EA_D,Image_D);
}

void UWComprehensiveTest::ClickedButtonExplaination()
{
	if (bQuestionTransitionInProgress)
	{
		return;
	}

	bQuestionTransitionInProgress = true;
	PlayAnimationReverse(QuestionShow);
	FTimerHandle ExplainationDelayShow;
	GetWorld()->GetTimerManager().SetTimer(ExplainationDelayShow,this, &UWComprehensiveTest::ClickedExplainShow,0.25f,false);
	
}

void UWComprehensiveTest::ClickedButtonNext()
{
	if (bQuestionTransitionInProgress || bButtonAble)
	{
		return;
	}

	bQuestionTransitionInProgress = true;
	if (CanvasPanel_Ques->GetVisibility() == ESlateVisibility::SelfHitTestInvisible)
	{
		PlayAnimationReverse(QuestionShow);
	}
	else if (CanvasPanel_explaination->GetVisibility() == ESlateVisibility::SelfHitTestInvisible)
	{
		PlayAnimationReverse(ExplainationShow);
	}
	
	FTimerHandle DelayShowNext;
	GetWorld()->GetTimerManager().SetTimer(DelayShowNext,this, &UWComprehensiveTest::ShowNextQue,0.25f,false);
	
}

void UWComprehensiveTest::ClickedExplainShow()
{
	PlayAnimation(ExplainationShow);
	bQuestionTransitionInProgress = false;
}

void UWComprehensiveTest::ClikedBack()
{
	if (bQuestionTransitionInProgress)
	{
		return;
	}

	bQuestionTransitionInProgress = true;
	PlayAnimationReverse(ExplainationShow);
	FTimerHandle QuesShow;
	GetWorld()->GetTimerManager().SetTimer(QuesShow,this, &UWComprehensiveTest::ClikedQuesShow,0.25f,false);
}

void UWComprehensiveTest::ClikedQuesShow()
{
	PlayAnimation(QuestionShow);
	bQuestionTransitionInProgress = false;
}

void UWComprehensiveTest::CheckSelectRight(UTextBlock* CurButton, EAnswer ButtonType,UImage* Image)
{
	if (!bButtonAble || bQuestionTransitionInProgress || !CurButton)
		return;

	const EAnswer RightAnswer = UIManager->TestsAry[QuesNum].RightAnswer;
	const FSlateColor Green(FLinearColor::Green);
	const FSlateColor Red(FLinearColor::Red);
	TextBlock_A->SetColorAndOpacity(RightAnswer == EAnswer::EA_A ? Green : Red);
	TextBlock_B->SetColorAndOpacity(RightAnswer == EAnswer::EA_B ? Green : Red);
	TextBlock_C->SetColorAndOpacity(RightAnswer == EAnswer::EA_C ? Green : Red);
	TextBlock_D->SetColorAndOpacity(RightAnswer == EAnswer::EA_D ? Green : Red);

	Image->SetBrushFromTexture(ButtonType == RightAnswer ? ResourceManager->RightChoice : ResourceManager->WrongChoice,false);
	Image->SetVisibility(ESlateVisibility::HitTestInvisible);
	
	if (ButtonType == RightAnswer)
	{
		PlaySoundRight();
	}
	else
	{
		PlaySoundWrong();
	}
	
	bButtonAble = false;
	HorizontalBox_hintnext->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
}


void UWComprehensiveTest::ButtonToWhite()
{
	TextBlock_A->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	TextBlock_B->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	TextBlock_C->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	TextBlock_D->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	Image_A->SetVisibility(ESlateVisibility::Hidden);
	Image_B->SetVisibility(ESlateVisibility::Hidden);
	Image_C->SetVisibility(ESlateVisibility::Hidden);
	Image_D->SetVisibility(ESlateVisibility::Hidden);
	bButtonAble = true;
}


void UWComprehensiveTest::ShowNextQue()
{
	
	if(QuesNum >= 2)
	{
		Border_BG->SetBrushFromTexture(ResourceManager->TestBG);
		SceneManager->CollisionClose();
		CanvasPanel_explaination->SetVisibility(ESlateVisibility::Collapsed);
		CanvasPanel_Ques->SetVisibility(ESlateVisibility::Collapsed);
		UIManager->bTimeStart = false;
		Hint->SetVisibility(ESlateVisibility::Hidden);
		if(ResourceManager->EndingLevelSequencePlayer)
		{
			PlayEndingSound();
			ResourceManager->EndingLevelSequencePlayer->Play();
			ResourceManager->EndingLevelSequencePlayer->OnFinished.AddDynamic(this, &UWComprehensiveTest::CreateBook);
			
		}
		
		return;
	}
	
	QuesNum++;
	InitQuestions();
	bQuestionTransitionInProgress = false;
}


void UWComprehensiveTest::CreateBook()
{
	UIManager->CreateVDWidget(EWidgetType::EWT_BookLaunch);

	
	//不用了吧 新版型号研究院把这个打开 发reportlog
	// TArray<AActor*> MySockets;
	// UGameplayStatics::GetAllActorsWithTag(GetWorld(),"MyBPSocket", MySockets);
	// AVDSocket* MyTCPSocket = Cast<AVDSocket>(MySockets[0]);
	// MyTCPSocket->SendData(); 
	// MyTCPSocket->SendLocalReportLog();

}
   
void UWComprehensiveTest::PlanScanSound()
{
	UGameplayStatics::PlaySound2D(this, ResourceManager->Scan);
}

void UWComprehensiveTest::PlayEndingSound()
{
	UGameplayStatics::PlaySound2D(this, ResourceManager->FactoryEnd);
}
