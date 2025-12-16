// CPP_GameInstance.cpp
#include "CPP_GameInstance.h"

#include "EndlessOnslaught/Items/CPP_PickupItem.h"
#include "EndlessOnslaught/Characters/Player/CPP_PlayerCharacter.h"

UCPP_GameInstance::UCPP_GameInstance()
{
	CurrentRound = 0;
	TotalKills = 0;
	TotalPlayTime = 0.0f;
	HighestRound = 0;

	DamageMultiplier = 1.0f;
	FireRateMultiplier = 1.0f;
	HealthMultiplier = 1.0f;
	MoveSpeedMultiplier = 1.0f;
	MaxAmmoBonus = 0;

	InitializeUpgrades();
}

void UCPP_GameInstance::AddItemPickup(EItemType ItemType)
{
	switch (ItemType)
	{
	case EItemType::AmmoBox:
		AmmoBoxCount++;
		break;
	case EItemType::Medkit:
		MedkitCount++;
		break;
	case EItemType::Canteen:
		CanteenCount++;
		break;
	case EItemType::Knife:
		KnifeCount++;
		break;
	case EItemType::Grenade:
		GrenadeCount++;
		break;
	}
}

void UCPP_GameInstance::ResetRoundStats()
{
	AmmoBoxCount = 0;
	MedkitCount = 0;
	CanteenCount = 0;
	KnifeCount = 0;
	GrenadeCount = 0;
}

void UCPP_GameInstance::AddKillScore()
{
	CurrentScore += 15;
	TotalScore += 15;
}

void UCPP_GameInstance::AddItemScore()
{
	CurrentScore += 10;
	TotalScore += 10;
}

void UCPP_GameInstance::EndRoundScore()
{
	CurrentScore = 0;
}

void UCPP_GameInstance::InitializeUpgrades()
{
	AllUpgrades.Empty();

	// 데미지 업그레이드
	FUpgradeData DamageUpgrade;
	DamageUpgrade.UpgradeType = EUpgradeType::Damage;
	DamageUpgrade.Name = TEXT("Damage Boost");
	DamageUpgrade.Description = TEXT("Increase weapon damage by 20%");
	DamageUpgrade.Value = 0.2f;
	AllUpgrades.Add(DamageUpgrade);

	// 연사속도 업그레이드
	FUpgradeData FireRateUpgrade;
	FireRateUpgrade.UpgradeType = EUpgradeType::FireRate;
	FireRateUpgrade.Name = TEXT("Fire Rate Boost");
	FireRateUpgrade.Description = TEXT("Increase fire rate by 15%");
	FireRateUpgrade.Value = 0.15f;
	AllUpgrades.Add(FireRateUpgrade);

	// 체력 업그레이드
	FUpgradeData HealthUpgrade;
	HealthUpgrade.UpgradeType = EUpgradeType::Health;
	HealthUpgrade.Name = TEXT("Health Boost");
	HealthUpgrade.Description = TEXT("Increase max health by 30%");
	HealthUpgrade.Value = 0.3f;
	AllUpgrades.Add(HealthUpgrade);

	// 탄약 업그레이드
	FUpgradeData AmmoUpgrade;
	AmmoUpgrade.UpgradeType = EUpgradeType::MaxAmmo;
	AmmoUpgrade.Name = TEXT("Extended Magazine");
	AmmoUpgrade.Description = TEXT("Increase max ammo by 10 rounds");
	AmmoUpgrade.Value = 10.0f;
	AllUpgrades.Add(AmmoUpgrade);

	// 이동속도 업그레이드
	FUpgradeData SpeedUpgrade;
	SpeedUpgrade.UpgradeType = EUpgradeType::MoveSpeed;
	SpeedUpgrade.Name = TEXT("Speed Boost");
	SpeedUpgrade.Description = TEXT("Increase movement speed by 15%");
	SpeedUpgrade.Value = 0.15f;
	AllUpgrades.Add(SpeedUpgrade);
}

void UCPP_GameInstance::SavePlayerStats(class ACPP_PlayerCharacter* Player)
{
	if (!Player) return;
    
	SavedDamageMultiplier = Player->DamageMultiplier;
	SavedMaxHealth = Player->MaxHealth;
	SavedCurrentHealth = Player->CurrentHealth;
	SavedMaxAmmo = Player->MaxAmmo;
}

void UCPP_GameInstance::LoadPlayerStats(class ACPP_PlayerCharacter* Player)
{
	if (!Player) return;
    
	// if (GEngine)
	// {
	// 	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, 
	// 		FString::Printf(TEXT("Loading: Damage=%.2f, Health=%.0f, Ammo=%d"), 
	// 		SavedDamageMultiplier, SavedMaxHealth, SavedMaxAmmo));
	// }
	
	Player->DamageMultiplier = SavedDamageMultiplier;
	Player->MaxHealth = SavedMaxHealth;
	Player->MaxAmmo = SavedMaxAmmo;
	
	// 마지막 라운드면 풀피로 시작, 아니면 저장된 체력
	if (bIsLastRound)
	{
		Player->CurrentHealth = Player->MaxHealth;
	}
	else
	{
		Player->CurrentHealth = SavedCurrentHealth;
	}
	
	Player->CurrentAmmo = SavedMaxAmmo;
}

void UCPP_GameInstance::GenerateRandomUpgrades()
{
	CurrentUpgradeOptions.Empty();

	if (AllUpgrades.Num() < 3)
	{
		UE_LOG(LogTemp, Warning, TEXT("Not enough upgrades available!"));
		return;
	}

	TArray<int32> UsedIndices;

	// 랜덤 3개 선택
	for (int32 i = 0; i < 3; i++)
	{
		int32 RandomIndex;
		do
		{
			RandomIndex = FMath::RandRange(0, AllUpgrades.Num() - 1);
		} while (UsedIndices.Contains(RandomIndex));

		UsedIndices.Add(RandomIndex);
		CurrentUpgradeOptions.Add(AllUpgrades[RandomIndex]);
	}
}

void UCPP_GameInstance::ApplyUpgrade(int32 UpgradeIndex)
{
	if (!CurrentUpgradeOptions.IsValidIndex(UpgradeIndex))
		return;

	FUpgradeData SelectedUpgrade = CurrentUpgradeOptions[UpgradeIndex];
	SelectedUpgrades.Add(SelectedUpgrade);

	// 업그레이드 적용
	switch (SelectedUpgrade.UpgradeType)
	{
	case EUpgradeType::Damage:
		DamageMultiplier += SelectedUpgrade.Value;
		break;

	case EUpgradeType::FireRate:
		FireRateMultiplier *= (1.0f - SelectedUpgrade.Value);
		break;

	case EUpgradeType::Health:
		HealthMultiplier += SelectedUpgrade.Value;
		break;

	case EUpgradeType::MaxAmmo:
		MaxAmmoBonus += static_cast<int32>(SelectedUpgrade.Value);
		break;

	case EUpgradeType::MoveSpeed:
		MoveSpeedMultiplier += SelectedUpgrade.Value;
		break;
	}

	CurrentUpgradeOptions.Empty();
}

void UCPP_GameInstance::StartNewGame()
{
	ResetStats();
	CurrentRound = 0;
	TotalKills = 0;
	TotalPlayTime = 0.0f;
	TotalDamageDealt = 0.0f;
	CurrentScore = 0;
	TotalScore = 0;
	bIsLastRound = false;  // 마지막 라운드 플래그 초기화
	SavedDamageMultiplier = 1.0f;
	SavedMaxHealth = 100.0f;
	SavedCurrentHealth = 100.0f;
	SavedMaxAmmo = 30;
}

void UCPP_GameInstance::NextRound()
{
	CurrentRound++;
	
	if (CurrentRound > HighestRound)
	{
		HighestRound = CurrentRound;
	}
}

void UCPP_GameInstance::AddKill()
{
	TotalKills++;
}

void UCPP_GameInstance::GameOver()
{
	UE_LOG(LogTemp, Warning, TEXT("Game Over! Total Kills: %d, Highest Round: %d"), TotalKills, HighestRound);
	
	// 게임오버 UI 표시는 PlayerCharacter에서 처리
}

void UCPP_GameInstance::ResetStats()
{
	DamageMultiplier = 1.0f;
	FireRateMultiplier = 1.0f;
	HealthMultiplier = 1.0f;
	MoveSpeedMultiplier = 1.0f;
	MaxAmmoBonus = 0;
	SelectedUpgrades.Empty();
}

void UCPP_GameInstance::AddDamageDealt(float Damage)
{
	TotalDamageDealt += Damage;
}
