// CPP_GameMode.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CPP_GameMode.generated.h"

UCLASS()
class ENDLESSONSLAUGHT_API ACPP_GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ACPP_GameMode();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	// 라운드 시스템
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Round")
	int32 CurrentRound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Round")
	float RoundDuration;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Round")
	float RemainingTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Round")
	float SpawnInterval;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Round")
	bool bIsEndlessRound = false;
	
	UFUNCTION(BlueprintCallable, Category = "Round")
	void StartRound();
	
	UFUNCTION(BlueprintCallable, Category = "Round")
	void EndRound();

	// 스폰 시스템
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn")
	TSubclassOf<class ACPP_EnemyCharacter> EnemyClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn")
	TArray<AActor*> SpawnPoints;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn")
	int32 MaxEnemiesPerRound;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spawn")
	int32 CurrentEnemyCount;
	
	UFUNCTION(BlueprintCallable, Category = "Spawn")
	void SpawnEnemy();

	// 인터페이스
	UFUNCTION(BlueprintImplementableEvent, Category = "UI")
	void ShowUpgradeSelection();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<class UUserWidget> RoundClearWidgetClass;

	void ShowRoundClearWidget();

	UFUNCTION(BlueprintCallable, Category = "Upgrade")
	void ApplyPlayerUpgrade(int32 UpgradeIndex);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void OnEnemyKilled();

	// 타이머
	FTimerHandle SpawnTimerHandle;
	FTimerHandle RoundTimerHandle;

	bool bIsRoundActive;

	// 게임 인스턴스 참조
	class UCPP_GameInstance* GameInstanceRef;
};