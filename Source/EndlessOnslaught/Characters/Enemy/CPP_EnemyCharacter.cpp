// CPP_EnemyCharacter.cpp
#include "CPP_EnemyCharacter.h"

#include "AIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Components/CapsuleComponent.h"
#include "Particles/ParticleSystemComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/AudioComponent.h"
#include "DrawDebugHelpers.h"
#include "EndlessOnslaught/Game/CPP_GameInstance.h"
#include "EndlessOnslaught/Game/CPP_GameMode.h"
#include "EndlessOnslaught/Items/CPP_PickupItem.h"
#include "EndlessOnslaught/UI/HUD/CPP_DamagePopup.h"
#include "EndlessOnslaught/UI/HUD/CPP_EnemyHealthBar.h"

ACPP_EnemyCharacter::ACPP_EnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// 스탯 초기화
	MaxHealth = 100.0f;
	CurrentHealth = MaxHealth;
	Damage = 10.0f;
	AttackRange = 150.0f;
	AttackCooldown = 1.5f;
	MovementSpeed = 400.0f;

	GetCharacterMovement()->MaxWalkSpeed = MovementSpeed;

	bCanAttack = true;
	HealthScaling = 1.0f;
	DamageScaling = 1.0f;
	
	// HP 바 위젯
	HealthBarWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBarWidget"));
	HealthBarWidget->SetupAttachment(RootComponent);
	HealthBarWidget->SetRelativeLocation(FVector(0, 0, 120));
	HealthBarWidget->SetWidgetSpace(EWidgetSpace::Screen);
	HealthBarWidget->SetDrawSize(FVector2D(150, 20));
}

void ACPP_EnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
    
	TargetPlayer = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
    
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->bOrientRotationToMovement = true;
		GetCharacterMovement()->bUseControllerDesiredRotation = false;
	}
}

void ACPP_EnemyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

float ACPP_EnemyCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (bIsDead) return 0.0f;
    
	// 피격 이펙트 (무조건 재생)
	if (HitEffect)
	{
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), HitEffect, GetActorLocation() + FVector(0, 0, 50));
	}
	
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	CurrentHealth -= ActualDamage;
	
	// 데미지 팝업
	ShowDamagePopup(ActualDamage);
	
	// HP 바 업데이트 (항상)
	if (HealthBarWidget)
	{
		UCPP_EnemyHealthBar* HealthBarUI = Cast<UCPP_EnemyHealthBar>(HealthBarWidget->GetWidget());
		if (HealthBarUI)
		{
			HealthBarUI->UpdateHealthBar(FMath::Max(CurrentHealth / MaxHealth, 0.0f));
		}
	}

	if (CurrentHealth <= 0.0f)
	{
		CurrentHealth = 0.0f;
		bIsDead = true;
		
		// 아이템 드랍
		DropItem();
		
		// HP 바 0으로 업데이트
		if (HealthBarWidget)
		{
			UCPP_EnemyHealthBar* HealthBarUI = Cast<UCPP_EnemyHealthBar>(HealthBarWidget->GetWidget());
			if (HealthBarUI)
			{
				HealthBarUI->UpdateHealthBar(0.0f);
			}
		}
		
		// AI 정지
		if (AAIController* AIC = Cast<AAIController>(GetController()))
		{
			AIC->StopMovement();
		}
        
		// 콜리전 비활성화
		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        
		// 피격 방향 계산
		float Duration = 0.0f;
		if (DamageCauser)
		{
			FVector ToAttacker = DamageCauser->GetActorLocation() - GetActorLocation();
			ToAttacker.Z = 0.0f;
			ToAttacker.Normalize();
            
			float DotProduct = FVector::DotProduct(GetActorForwardVector(), ToAttacker);
            
			// 앞에서 맞음 (Dot > 0)
			if (DotProduct > 0.0f && DeathBwdMontage)
			{
				Duration = PlayAnimMontage(DeathBwdMontage);
			}
			// 뒤에서 맞음 (Dot < 0)
			else if (DeathFwdMontage)
			{
				Duration = PlayAnimMontage(DeathFwdMontage);
			}
		}
        
		if (Duration > 0.0f)
		{
			// 몽타주 끝나기 0.1초 전에 제거
			GetWorldTimerManager().SetTimer(DeathTimerHandle, this, &ACPP_EnemyCharacter::DestroyEnemy, Duration - 0.2f, false);
		}
		else
		{
			DestroyEnemy();
		}
        
		// 킬 카운트
		if (AGameModeBase* GM = GetWorld()->GetAuthGameMode())
		{
			if (ACPP_GameMode* GameMode = Cast<ACPP_GameMode>(GM))
			{
				GameMode->OnEnemyKilled();
			}
		}
        
		OnDeath();
	}
	else
    	{
			// 피격 시 어그로
			bIsAggro = true;

			// 피격 애니메이션
    		if (HitReactMontage)
    		{
    			PlayAnimMontage(HitReactMontage);
    		}
    	}

	return ActualDamage;
}

void ACPP_EnemyCharacter::FireAtPlayer()
{
	if (!TargetPlayer) return;

	FVector Start = GetMesh()->GetSocketLocation(FName("Muzzle"));  // 총구 소켓
	if (Start.IsZero())
	{
		Start = GetActorLocation() + FVector(0, 0, 50);
	}

	// 적 사격 사운드 재생
	USoundWave* EnemyFireSound = Cast<USoundWave>(StaticLoadObject(USoundWave::StaticClass(), nullptr, TEXT("/Game/SoundEffects/080902shotgun-39753.080902shotgun-39753")));
	if (EnemyFireSound)
	{
		// 감쇠 설정 객체 동적 생성
		USoundAttenuation* AttenuationSettings = NewObject<USoundAttenuation>(this);
		if (AttenuationSettings)
		{
			AttenuationSettings->Attenuation.bSpatialize = true;
			AttenuationSettings->Attenuation.bAttenuate = true;
			AttenuationSettings->Attenuation.AttenuationShapeExtents = FVector(400.0f, 0.0f, 0.0f);
			AttenuationSettings->Attenuation.FalloffDistance = 3000.0f;
			AttenuationSettings->Attenuation.DistanceAlgorithm = EAttenuationDistanceModel::Linear;
			AttenuationSettings->Attenuation.SpatializationAlgorithm = ESoundSpatializationAlgorithm::SPATIALIZATION_Default;

			UGameplayStatics::SpawnSoundAtLocation(GetWorld(), EnemyFireSound, Start, FRotator::ZeroRotator, 0.3f, 1.0f, 0.0f, AttenuationSettings);
		}
	}
    
	// 총구 화염
	if (MuzzleFlash)
	{
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), MuzzleFlash, Start, GetActorRotation());
	}
	
	FVector TargetLocation = TargetPlayer->GetActorLocation() + FVector(0, 0, 50);
	FVector Direction = (TargetLocation - Start).GetSafeNormal();
    
	// 정확도에 따른 오차 적용
	float InaccuracyAngle = (1.0f - CurrentAccuracy) * 15.0f;  // 최대 15도 오차
	FRotator SpreadRotation = Direction.Rotation();
	SpreadRotation.Yaw += FMath::RandRange(-InaccuracyAngle, InaccuracyAngle);
	SpreadRotation.Pitch += FMath::RandRange(-InaccuracyAngle, InaccuracyAngle);
	Direction = SpreadRotation.Vector();
    
	FVector End = Start + Direction * 5000.0f;

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Pawn, QueryParams);
    
	FVector EndPoint = bHit ? HitResult.ImpactPoint : End;

	// 총알 궤적
	if (BulletTracer)
	{
		float Distance = FVector::Dist(Start, EndPoint);
        
		UParticleSystemComponent* TracerComp = UGameplayStatics::SpawnEmitterAtLocation(
			GetWorld(), 
			BulletTracer, 
			Start,
			Direction.Rotation()
		);
        
		if (TracerComp)
		{
			float Speed = 15000.0f;
			float Duration = Distance / Speed;
            
			// 기존 타이머 클리어
			GetWorldTimerManager().ClearTimer(TracerMoveTimer);
			GetWorldTimerManager().ClearTimer(TracerDestroyTimer);
			
			// Weak Pointer로 안전하게 캡처
			TWeakObjectPtr<UParticleSystemComponent> WeakTracer = TracerComp;

			FTimerDelegate MoveDelegate;
			MoveDelegate.BindLambda([WeakTracer, Direction, Speed]()
			{
				if (WeakTracer.IsValid())
				{
					WeakTracer->AddWorldOffset(Direction * Speed * 0.016f);
				}
			});
            
			GetWorldTimerManager().SetTimer(TracerMoveTimer, MoveDelegate, 0.016f, true);
          
			FTimerDelegate DestroyDelegate;
			DestroyDelegate.BindLambda([WeakTracer, this]()
		  {
			 if (WeakTracer.IsValid())
			 {
				WeakTracer->DestroyComponent();
			 }
			 GetWorldTimerManager().ClearTimer(TracerMoveTimer);
		  });
            
			GetWorldTimerManager().SetTimer(TracerDestroyTimer, DestroyDelegate, Duration, false);
		}
	}

	if (bHit && HitResult.GetActor() == TargetPlayer)
	{
		UGameplayStatics::ApplyDamage(TargetPlayer, Damage * DamageScaling, GetController(), this, UDamageType::StaticClass());
	}
    
	// 디버그 라인
	// DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, 1.0f);
}

void ACPP_EnemyCharacter::DestroyEnemy()
{
	Destroy();
}

void ACPP_EnemyCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(TracerMoveTimer);
	GetWorldTimerManager().ClearTimer(TracerDestroyTimer);
	GetWorldTimerManager().ClearTimer(AttackTimerHandle);
	GetWorldTimerManager().ClearTimer(DeathTimerHandle);
    
	Super::EndPlay(EndPlayReason);
}

void ACPP_EnemyCharacter::ShowDamagePopup(float DamageAmount)
{
	if (!DamagePopupClass) return;

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC) return;

	UCPP_DamagePopup* Popup = CreateWidget<UCPP_DamagePopup>(PC, DamagePopupClass);
	if (Popup)
	{
		Popup->SetDamage(DamageAmount);
		Popup->AddToViewport();

		FVector WorldLocation = GetActorLocation() + FVector(0, 0, 150);
		FVector2D ScreenPosition;
        
		if (PC->ProjectWorldLocationToScreen(WorldLocation, ScreenPosition))
		{
			ScreenPosition.X += FMath::RandRange(-30.0f, 30.0f);
            
			Popup->SetPositionInViewport(ScreenPosition, true);
		}
	}
}

void ACPP_EnemyCharacter::DropItem()
{
	// 마지막 라운드면 드랍 안함
	if (UCPP_GameInstance* GI = Cast<UCPP_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld())))
	{
		if (GI->bIsLastRound) return;
	}
	
	if (FMath::FRand() > ItemDropChance) return;

	if (PickupItemClass)
	{
		FVector SpawnLocation = GetActorLocation();
		FRotator SpawnRotation = FRotator::ZeroRotator;
        
		ACPP_PickupItem* Item = GetWorld()->SpawnActor<ACPP_PickupItem>(PickupItemClass, SpawnLocation, SpawnRotation);
		if (Item)
		{
			// 랜덤 아이템 타입
			int32 RandomType = FMath::RandRange(0, 4);
			Item->SetItemType(static_cast<EItemType>(RandomType));
		}
	}
}

void ACPP_EnemyCharacter::AttackPlayer()
{
	if (!bCanAttack || !TargetPlayer || bIsDead)
		return;

	bCanAttack = false;

	// 공격 애니메이션
	if (AttackMontage)
	{
		PlayAnimMontage(AttackMontage);
	}

	// 발사
	FireAtPlayer();

	// 쿨다운
	GetWorldTimerManager().SetTimer(AttackTimerHandle, [this]()
	{
		bCanAttack = true;
	}, AttackCooldown, false);
}

void ACPP_EnemyCharacter::ApplyDifficultyScaling(int32 RoundNumber)
{
	// 기본: 라운드당 20% 증가 (기존 10% -> 20% 상향)
	float BaseScaleFactor = 1.0f + (RoundNumber * 0.2f);
	float TimeScaleFactor = 0.0f;

	// 3라운드(무한 모드)인 경우 시간 비례 난이도 추가
	if (UCPP_GameInstance* GI = Cast<UCPP_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld())))
	{
		if (GI->bIsLastRound)
		{
			// 60초마다 20%씩 추가로 강해짐
			float SurvivalTime = GI->LastRoundSurvivalTime;
			TimeScaleFactor = (SurvivalTime / 60.0f) * 0.2f;
		}
	}
	
	float FinalScaleFactor = BaseScaleFactor + TimeScaleFactor;
    
	HealthScaling = FinalScaleFactor;
	DamageScaling = FinalScaleFactor;

	MaxHealth = 100.0f * HealthScaling;
	CurrentHealth = MaxHealth;
	Damage = 10.0f * DamageScaling;
    
	// 정확도 스케일링
	CurrentAccuracy = FMath::Clamp(BaseAccuracy + (RoundNumber * AccuracyPerRound), 0.0f, 0.9f);
	
	// 3라운드라면 정확도도 시간에 따라 약간씩 더 상승 (최대 95%까지)
	if (TimeScaleFactor > 0.0f)
	{
		CurrentAccuracy = FMath::Clamp(CurrentAccuracy + (TimeScaleFactor * 0.1f), 0.0f, 0.95f);
	}
}