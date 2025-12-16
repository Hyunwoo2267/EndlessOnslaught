// CPP_PlayerCharacter.h
#pragma once

#include "CoreMinimal.h"
#include "EndlessOnslaught/UI/HUD/CPP_HUDWidget.h"
#include "GameFramework/Character.h"
#include "Blueprint/UserWidget.h"
#include "CPP_PlayerCharacter.generated.h"

UCLASS()
class ENDLESSONSLAUGHT_API ACPP_PlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ACPP_PlayerCharacter();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// 컴포넌트
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UCameraComponent* FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class USkeletalMeshComponent* WeaponMesh;

	// 플레이어 스탯
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MaxHealth;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
	float CurrentHealth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float BaseDamage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float FireRate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	int32 MaxAmmo;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
	int32 CurrentAmmo;

	// 입력 함수
	void MoveForward(float Value);
	void MoveRight(float Value);
	void Turn(float Value);
	void LookUp(float Value);
	void StartFire();
	void StopFire();
	void Reload();
	void StartAiming();
	void StopAiming();

	// 전투 함수
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void Fire();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	UAnimMontage* FireMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	UAnimMontage* ReloadMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	UAnimMontage* HitReactMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	UAnimMontage* DeathMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	UAnimMontage* JumpMontage;

	virtual void Jump() override;

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	bool bIsDead = false;

	void OnDeath();

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	bool bIsReloading = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float MaxDamageRange = 1000.0f;  // 최대 데미지 거리

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float MinDamageRange = 5000.0f;  // 최소 데미지 거리

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float MinDamageMultiplier = 0.3f;  // 최소 데미지 배율 (30%)
	
	// 타이머
	FTimerHandle FireTimerHandle;
	FTimerHandle ReloadTimerHandle;
	bool bIsFiring;
	bool bIsAiming;

	// 업그레이드 데이터
	UPROPERTY(BlueprintReadWrite, Category = "Upgrades")
	float DamageMultiplier;

	UPROPERTY(BlueprintReadWrite, Category = "Upgrades")
	float FireRateMultiplier;

	UPROPERTY(BlueprintReadWrite, Category = "Upgrades")
	float HealthMultiplier;
	
	// 이펙트
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	UParticleSystem* MuzzleFlash;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	class UParticleSystem* BulletTracer;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	FName MuzzleSocketName = "Muzzle_01";
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	UParticleSystem* HitEffect;

	// 발소리
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundWave* FootstepSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	float FootstepInterval; // 발소리 재생 간격

	float TimeSinceLastFootstep; // 마지막 발소리 재생 후 경과 시간
	
	// 인터페이스
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<class UUserWidget> GameOverWidgetClass;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> HUDWidgetClass;
	
	UPROPERTY(BlueprintReadOnly, Category = "UI")
	UCPP_HUDWidget* HUDWidget;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<class UUserWidget> GameEndWidgetClass;

	// HUD 제거 함수 추가
	UFUNCTION(BlueprintCallable, Category = "UI")
	void RemoveHUD();
	
	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
	
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	FTimerHandle DeathTimer;
	FTimerHandle TracerMoveTimer;
	FTimerHandle TracerDestroyTimer;
};