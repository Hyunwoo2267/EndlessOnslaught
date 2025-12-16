// CPP_EnemyCharacter.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CPP_EnemyCharacter.generated.h"

UCLASS()
class ENDLESSONSLAUGHT_API ACPP_EnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ACPP_EnemyCharacter();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;
	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	// 스탯
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MaxHealth;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
	float CurrentHealth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Damage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float AttackCooldown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MovementSpeed;

	// 난이도 스케일링
	UPROPERTY(BlueprintReadWrite, Category = "Difficulty")
	float HealthScaling;

	UPROPERTY(BlueprintReadWrite, Category = "Difficulty")
	float DamageScaling;

	// 전투
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void AttackPlayer();

	UFUNCTION(BlueprintImplementableEvent, Category = "Combat")
	void OnDeath();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void ApplyDifficultyScaling(int32 RoundNumber);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	UAnimMontage* DeathFwdMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	UAnimMontage* DeathBwdMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	UAnimMontage* HitReactMontage;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	bool bIsDead = false;

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	bool bIsAggro = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AttackRange = 1000.0f;  // 사격 거리

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	UAnimMontage* AttackMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float BaseAccuracy = 0.3f;  // 초기 정확도 30%

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AccuracyPerRound = 0.05f;  // 라운드당 5% 증가

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	float CurrentAccuracy = 0.3f;

	void FireAtPlayer();
	
	FTimerHandle AttackTimerHandle;
	bool bCanAttack;

	UPROPERTY(BlueprintReadOnly, Category = "Target")
	AActor* TargetPlayer;
	
	FTimerHandle DeathTimerHandle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	UParticleSystem* HitEffect;
	
	// 이펙트
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	UParticleSystem* MuzzleFlash;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	class UParticleSystem* BulletTracer;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	FName MuzzleSocketName = "Muzzle";
	
	void DestroyEnemy();
	
	FTimerHandle TracerMoveTimer;
	FTimerHandle TracerDestroyTimer;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	// 인터페이스
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	class UWidgetComponent* HealthBarWidget;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<class UUserWidget> DamagePopupClass;

	void ShowDamagePopup(float DamageAmount);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	float ItemDropChance = 0.3f;  // 30% 확률

	// 아이템
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	TSubclassOf<class ACPP_PickupItem> PickupItemClass;

	void DropItem();
};