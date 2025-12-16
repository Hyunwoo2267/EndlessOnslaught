// CPP_GameInstance.h
#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "CPP_GameInstance.generated.h"

UENUM(BlueprintType)
enum class EUpgradeType : uint8
{
	Damage UMETA(DisplayName = "Damage Boost"),
	FireRate UMETA(DisplayName = "Fire Rate Boost"),
	Health UMETA(DisplayName = "Health Boost"),
	MaxAmmo UMETA(DisplayName = "Max Ammo Boost"),
	MoveSpeed UMETA(DisplayName = "Movement Speed Boost")
};

USTRUCT(BlueprintType)
struct FUpgradeData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EUpgradeType UpgradeType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Name;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Description;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Value;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* Icon;

	FUpgradeData()
	{
		UpgradeType = EUpgradeType::Damage;
		Name = TEXT("Unknown");
		Description = TEXT("");
		Value = 0.0f;
		Icon = nullptr;
	}
};

UCLASS()
class ENDLESSONSLAUGHT_API UCPP_GameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UCPP_GameInstance();

	// 게임 진행 상태
	UPROPERTY(BlueprintReadOnly, Category = "Game State")
	int32 CurrentRound;

	UPROPERTY(BlueprintReadOnly, Category = "Game State")
	int32 TotalKills;

	UPROPERTY(BlueprintReadOnly, Category = "Game State")
	float TotalPlayTime;

	UPROPERTY(BlueprintReadOnly, Category = "Game State")
	int32 HighestRound;
	
	UPROPERTY(BlueprintReadOnly, Category = "Game State")
	float TotalDamageDealt = 0.0f;
	
	UPROPERTY(BlueprintReadWrite, Category = "Game State")
	bool bIsLastRound = false;

	UPROPERTY(BlueprintReadOnly, Category = "Game State")
	float LastRoundSurvivalTime = 0.0f;

	UFUNCTION(BlueprintCallable, Category = "Game State")
	void AddDamageDealt(float Damage);
	
	UFUNCTION(BlueprintCallable, Category = "Game State")
	void StartNewGame();

	UFUNCTION(BlueprintCallable, Category = "Game State")
	void NextRound();

	UFUNCTION(BlueprintCallable, Category = "Game State")
	void AddKill();

	UFUNCTION(BlueprintCallable, Category = "Game State")
	void GameOver();

	UFUNCTION(BlueprintCallable, Category = "Game State")
	void ResetStats();

	// 업그레이드 시스템
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades")
	TArray<FUpgradeData> CurrentUpgradeOptions;

	UPROPERTY(BlueprintReadOnly, Category = "Upgrades")
	TArray<FUpgradeData> SelectedUpgrades;

	// 플레이어 영구 스탯
	UPROPERTY(BlueprintReadWrite, Category = "Player Stats")
	float DamageMultiplier;

	UPROPERTY(BlueprintReadWrite, Category = "Player Stats")
	float FireRateMultiplier;

	UPROPERTY(BlueprintReadWrite, Category = "Player Stats")
	float HealthMultiplier;

	UPROPERTY(BlueprintReadWrite, Category = "Player Stats")
	float MoveSpeedMultiplier;

	UPROPERTY(BlueprintReadWrite, Category = "Player Stats")
	int32 MaxAmmoBonus;
	
	// 플레이어 스탯 저장
	UPROPERTY(BlueprintReadWrite, Category = "Player Stats")
	float SavedDamageMultiplier = 1.0f;

	UPROPERTY(BlueprintReadWrite, Category = "Player Stats")
	float SavedMaxHealth = 100.0f;

	UPROPERTY(BlueprintReadWrite, Category = "Player Stats")
	float SavedCurrentHealth = 100.0f;

	UPROPERTY(BlueprintReadWrite, Category = "Player Stats")
	int32 SavedMaxAmmo = 30;

	UFUNCTION(BlueprintCallable, Category = "Player Stats")
	void SavePlayerStats(class ACPP_PlayerCharacter* Player);

	UFUNCTION(BlueprintCallable, Category = "Player Stats")
	void LoadPlayerStats(class ACPP_PlayerCharacter* Player);

	// 함수
	UFUNCTION(BlueprintCallable, Category = "Upgrades")
	void GenerateRandomUpgrades();

	UFUNCTION(BlueprintCallable, Category = "Upgrades")
	void ApplyUpgrade(int32 UpgradeIndex);
	
	// 아이템 수집 카운트
	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	int32 AmmoBoxCount = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	int32 MedkitCount = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	int32 CanteenCount = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	int32 KnifeCount = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	int32 GrenadeCount = 0;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void AddItemPickup(EItemType ItemType);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void ResetRoundStats();
	
	// 스코어
	UPROPERTY(BlueprintReadOnly, Category = "Score")
	int32 CurrentScore = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Score")
	int32 TotalScore = 0;

	UFUNCTION(BlueprintCallable, Category = "Score")
	void AddKillScore();

	UFUNCTION(BlueprintCallable, Category = "Score")
	void AddItemScore();

	UFUNCTION(BlueprintCallable, Category = "Score")
	void EndRoundScore();
	
private:
	TArray<FUpgradeData> AllUpgrades;
	void InitializeUpgrades();
};