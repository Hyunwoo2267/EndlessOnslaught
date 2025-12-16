// CPP_GameMode.cpp
#include "CPP_GameMode.h"
#include "CPP_GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "EngineUtils.h"
#include "EndlessOnslaught/Characters/Player/CPP_PlayerCharacter.h"
#include "EndlessOnslaught/Characters/Enemy/CPP_EnemyCharacter.h"
#include "EndlessOnslaught/AI/CPP_EnemyAIController.h"
#include "GameFramework/CharacterMovementComponent.h"

ACPP_GameMode::ACPP_GameMode()
{
	PrimaryActorTick.bCanEverTick = true;

	// 플레이어 캐릭터 설정
	DefaultPawnClass = ACPP_PlayerCharacter::StaticClass();

	// 라운드 설정
	CurrentRound = 0;
	RoundDuration = 120.0f; // 2분
	RemainingTime = RoundDuration;
	SpawnInterval = 3.0f;
	MaxEnemiesPerRound = 50;
	CurrentEnemyCount = 0;
	bIsRoundActive = false;
}

void ACPP_GameMode::BeginPlay()
{
	Super::BeginPlay();

	FString LevelName = GetWorld()->GetMapName();
	if (LevelName.Contains("MainMenu"))
	{
		return;
	}
	
	// 게임 인스턴스 참조
	GameInstanceRef = Cast<UCPP_GameInstance>(GetGameInstance());
	
	// 맵에 따라 라운드 설정
	if (LevelName.Contains("Stage_Map_01"))
	{
		CurrentRound = 1;
		RoundDuration = 90.0f;
		SpawnInterval = 4.0f;
		bIsEndlessRound = false;
		
		// 1라운드에서만 StartNewGame 호출
		if (GameInstanceRef)
		{
			GameInstanceRef->StartNewGame();
		}
	}
	else if (LevelName.Contains("Stage_Map_02"))
	{
		CurrentRound = 2;
		RoundDuration = 90.0f;
		SpawnInterval = 2.5f;
		bIsEndlessRound = false;
	}
	else if (LevelName.Contains("Stage_Map_Last"))
	{
		CurrentRound = 3;
		RemainingTime = 0.0f;
		SpawnInterval = 2.0f;
		bIsEndlessRound = true;
		if (GameInstanceRef)
		{
			GameInstanceRef->bIsLastRound = true;
		}
	}
	
	if (GameInstanceRef)
	{
		GameInstanceRef->CurrentRound = CurrentRound;
		if (CurrentRound > GameInstanceRef->HighestRound)
		{
			GameInstanceRef->HighestRound = CurrentRound;
		}
	}

	// 스폰 포인트 찾기 (태그로 검색)
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsWithTag(GetWorld(), FName("EnemySpawnPoint"), FoundActors);
	SpawnPoints = FoundActors;

	// 첫 라운드 시작
	StartRound();
}

void ACPP_GameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsRoundActive)
	{
		if (GameInstanceRef)
		{
			GameInstanceRef->TotalPlayTime += DeltaTime;
		}

		if (bIsEndlessRound)
		{
			// 3라운드: 시간 증가
			RemainingTime += DeltaTime;
			if (GameInstanceRef)
			{
				GameInstanceRef->LastRoundSurvivalTime = RemainingTime;
			}
		}
		else
		{
			// 1-2라운드: 시간 감소
			RemainingTime -= DeltaTime;
			if (RemainingTime <= 0.0f)
			{
				EndRound();
			}
		}
	}
}

void ACPP_GameMode::StartRound()
{
	// 무한 라운드가 아닐 때만 남은 시간 설정 (무한 라운드는 0부터 시작)
	if (!bIsEndlessRound)
	{
		RemainingTime = RoundDuration;
	}
	
	CurrentEnemyCount = 0;
	bIsRoundActive = true;

	// 스폰 타이머 시작
	GetWorldTimerManager().SetTimer(SpawnTimerHandle, this, &ACPP_GameMode::SpawnEnemy, SpawnInterval, true);
}

void ACPP_GameMode::EndRound()
{
	bIsRoundActive = false;

	// 스폰 타이머 정지
	GetWorldTimerManager().ClearTimer(SpawnTimerHandle);

	// 모든 적 제거
	for (TActorIterator<ACPP_EnemyCharacter> It(GetWorld()); It; ++It)
	{
		(*It)->Destroy();
	}
	
	// HUD 숨기기
	ACPP_PlayerCharacter* Player = Cast<ACPP_PlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	if (Player)
	{
		Player->RemoveHUD();
	}

	// 라운드 클리어 위젯 표시
	ShowRoundClearWidget();
}

void ACPP_GameMode::SpawnEnemy()
{
	if (!EnemyClass || SpawnPoints.Num() == 0)
		return;

	if (CurrentEnemyCount >= MaxEnemiesPerRound)
		return;

	// 랜덤 스폰 포인트 선택
	int32 RandomIndex = FMath::RandRange(0, SpawnPoints.Num() - 1);
	AActor* SpawnPoint = SpawnPoints[RandomIndex];

	if (SpawnPoint)
	{
		FVector SpawnLocation = SpawnPoint->GetActorLocation();
		FRotator SpawnRotation = SpawnPoint->GetActorRotation();

		// 적 스폰
		ACPP_EnemyCharacter* Enemy = GetWorld()->SpawnActor<ACPP_EnemyCharacter>(EnemyClass, SpawnLocation, SpawnRotation);
		
		if (Enemy)
		{
			// 난이도 스케일링 적용
			Enemy->ApplyDifficultyScaling(CurrentRound);
			
			// AI 컨트롤러 할당
			Enemy->SpawnDefaultController();
			
			CurrentEnemyCount++;
		}
	}
}

void ACPP_GameMode::ShowRoundClearWidget()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC && RoundClearWidgetClass)
	{
		UUserWidget* Widget = CreateWidget<UUserWidget>(PC, RoundClearWidgetClass);
		if (Widget)
		{
			Widget->AddToViewport();
			PC->bShowMouseCursor = true;
			PC->SetInputMode(FInputModeUIOnly());
		}
	}
}

void ACPP_GameMode::ApplyPlayerUpgrade(int32 UpgradeIndex)
{
	if (GameInstanceRef)
	{
		GameInstanceRef->ApplyUpgrade(UpgradeIndex);
	}

	ACPP_PlayerCharacter* Player = Cast<ACPP_PlayerCharacter>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	
	if (Player && GameInstanceRef)
	{
		// 게임 인스턴스의 스탯을 플레이어에게 적용
		Player->DamageMultiplier = GameInstanceRef->DamageMultiplier;
		Player->FireRateMultiplier = GameInstanceRef->FireRateMultiplier;
		Player->HealthMultiplier = GameInstanceRef->HealthMultiplier;
		Player->MaxAmmo += GameInstanceRef->MaxAmmoBonus;
		Player->CurrentAmmo = Player->MaxAmmo;
		Player->MaxHealth *= GameInstanceRef->HealthMultiplier;
		Player->CurrentHealth = Player->MaxHealth;
		
		// 이동속도 적용
		if (Player->GetCharacterMovement())
		{
			Player->GetCharacterMovement()->MaxWalkSpeed *= GameInstanceRef->MoveSpeedMultiplier;
		}
	}

	// 다음 라운드 시작
	StartRound();
}

void ACPP_GameMode::OnEnemyKilled()
{
	if (GameInstanceRef)
	{
		GameInstanceRef->AddKill();
		GameInstanceRef->AddKillScore();
	}
	
	// 현재 적 카운트 감소 (그래야 새 적이 스폰됨)
	if (CurrentEnemyCount > 0)
	{
		CurrentEnemyCount--;
	}
}