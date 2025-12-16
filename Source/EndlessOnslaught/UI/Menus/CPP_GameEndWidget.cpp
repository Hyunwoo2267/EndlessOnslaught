#include "CPP_GameEndWidget.h"
#include "EndlessOnslaught/Characters/Player/CPP_PlayerCharacter.h"
#include "EndlessOnslaught/Game/CPP_GameInstance.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

void UCPP_GameEndWidget::NativeConstruct()
{
    Super::NativeConstruct();

    UCPP_GameInstance* GI = Cast<UCPP_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
    ACPP_PlayerCharacter* Player = Cast<ACPP_PlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));

    if (GI)
    {
        // 총 플레이 시간
        int32 TotalMin = FMath::FloorToInt(GI->TotalPlayTime / 60.0f);
        int32 TotalSec = FMath::FloorToInt(FMath::Fmod(GI->TotalPlayTime, 60.0f));
        TotalPlayTimeText->SetText(FText::FromString(FString::Printf(TEXT("%02d:%02d"), TotalMin, TotalSec)));

        // 마지막 라운드 생존 시간
        int32 LastMin = FMath::FloorToInt(GI->LastRoundSurvivalTime / 60.0f);
        int32 LastSec = FMath::FloorToInt(FMath::Fmod(GI->LastRoundSurvivalTime, 60.0f));
        LastRoundTimeText->SetText(FText::FromString(FString::Printf(TEXT("%02d:%02d"), LastMin, LastSec)));

        // 총 처치 수
        TotalKillsText->SetText(FText::FromString(FString::Printf(TEXT("%d"), GI->TotalKills)));

        // 총 피해량
        TotalDamageText->SetText(FText::FromString(FString::Printf(TEXT("%.0f"), GI->TotalDamageDealt)));
        
        TotalScoreText->SetText(FText::FromString(FString::Printf(TEXT("%d"), GI->TotalScore)));
    }

    if (Player)
    {
        FinalDamageMultiplierText->SetText(FText::FromString(FString::Printf(TEXT("%.0f%%"), Player->DamageMultiplier * 100.0f)));
        FinalMaxHealthText->SetText(FText::FromString(FString::Printf(TEXT("%.0f"), Player->MaxHealth)));
        FinalMaxAmmoText->SetText(FText::FromString(FString::Printf(TEXT("%d"), Player->MaxAmmo)));
    }
}

void UCPP_GameEndWidget::RestartGame()
{
    APlayerController* PC = GetWorld()->GetFirstPlayerController();
    if (PC)
    {
        PC->SetInputMode(FInputModeGameOnly());
        PC->bShowMouseCursor = false;
    }
    
    // 게임 상태 리셋
    if (UCPP_GameInstance* GI = Cast<UCPP_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld())))
    {
        GI->bIsLastRound = false;
        GI->LastRoundSurvivalTime = 0.0f;
        GI->StartNewGame();
    }
    
    UGameplayStatics::OpenLevel(GetWorld(), FName("Stage_Map_01"));
}

void UCPP_GameEndWidget::ReturnToMainMenu()
{
    if (UCPP_GameInstance* GI = Cast<UCPP_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld())))
    {
        GI->bIsLastRound = false;
        GI->LastRoundSurvivalTime = 0.0f;
    }
    
    UGameplayStatics::OpenLevel(GetWorld(), FName("MainMenu"));
}