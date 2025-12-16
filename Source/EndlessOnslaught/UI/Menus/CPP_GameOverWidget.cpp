#include "CPP_GameOverWidget.h"
#include "Components/TextBlock.h"
#include "EndlessOnslaught/Game/CPP_GameInstance.h"
#include "Kismet/GameplayStatics.h"

void UCPP_GameOverWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (UCPP_GameInstance* GI = Cast<UCPP_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld())))
	{
		// 생존 시간 (분:초 형식)
		int32 Minutes = FMath::FloorToInt(GI->TotalPlayTime / 60.0f);
		int32 Seconds = FMath::FloorToInt(FMath::Fmod(GI->TotalPlayTime, 60.0f));
		SurvivalTimeText->SetText(FText::FromString(FString::Printf(TEXT("%02d:%02d"), Minutes, Seconds)));

		// 처치 수
		KillsText->SetText(FText::FromString(FString::Printf(TEXT("%d"), GI->TotalKills)));

		// 입힌 피해량
		DamageDealtText->SetText(FText::FromString(FString::Printf(TEXT("%.0f"), GI->TotalDamageDealt)));
		
		// 스코어
		ScoreText->SetText(FText::FromString(FString::Printf(TEXT("%d"), GI->TotalScore)));
	}
}

void UCPP_GameOverWidget::RestartGame()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC)
	{
		PC->SetInputMode(FInputModeGameOnly());
		PC->bShowMouseCursor = false;
	}
	
	UGameplayStatics::OpenLevel(GetWorld(), FName("Stage_Map_01"));
}

void UCPP_GameOverWidget::ReturnToMainMenu()
{
	UGameplayStatics::OpenLevel(GetWorld(), FName("MainMenu"));
}