#include "CPP_HUDWidget.h"
#include "EndlessOnslaught/Characters/Player/CPP_PlayerCharacter.h"
#include "EndlessOnslaught/Game/CPP_GameMode.h"
#include "EndlessOnslaught/Game/CPP_GameInstance.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Kismet/GameplayStatics.h"

void UCPP_HUDWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UCPP_HUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	UpdateHUD();
}

void UCPP_HUDWidget::SetCrosshairVisibility(bool bVisible)
{
	if (CrosshairImage)
	{
		CrosshairImage->SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	}
}

void UCPP_HUDWidget::HideHUD()
{
	SetVisibility(ESlateVisibility::Collapsed);
}

void UCPP_HUDWidget::UpdateHUD()
{
	// 플레이어 정보
	if (ACPP_PlayerCharacter* Player = Cast<ACPP_PlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)))
	{
		float HealthPercent = Player->CurrentHealth / Player->MaxHealth;
		HealthBar->SetPercent(HealthPercent);
		HealthText->SetText(FText::FromString(FString::Printf(TEXT("%.0f / %.0f"), Player->CurrentHealth, Player->MaxHealth)));
		AmmoText->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), Player->CurrentAmmo, Player->MaxAmmo)));
	}

	// 게임모드 정보
	if (ACPP_GameMode* GM = Cast<ACPP_GameMode>(UGameplayStatics::GetGameMode(GetWorld())))
	{
		RoundText->SetText(FText::FromString(FString::Printf(TEXT("Round %d"), GM->CurrentRound)));
		TimeText->SetText(FText::FromString(FString::Printf(TEXT("%.0f"), GM->RemainingTime)));
	}

	// 게임인스턴스 정보
	if (UCPP_GameInstance* GI = Cast<UCPP_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld())))
	{
		KillText->SetText(FText::FromString(FString::Printf(TEXT("Kills: %d"), GI->TotalKills)));
	}
}
