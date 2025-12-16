// CPP_PlayerCharacter.cpp
#include "CPP_PlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "Particles/ParticleSystemComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "EndlessOnslaught/Game/CPP_GameInstance.h"
#include "EndlessOnslaught/Items/CPP_PickupItem.h"
#include "EndlessOnslaught/UI/HUD/CPP_HUDWidget.h"

ACPP_PlayerCharacter::ACPP_PlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// 카메라 붐 설정
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 300.0f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->SocketOffset = FVector(0.0f, 50.0f, 70.0f);

	// 카메라 설정
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// TPS용 회전 설정
	bUseControllerRotationYaw = true;  // false → true로 변경
	GetCharacterMovement()->bOrientRotationToMovement = false;  // true → false로 변경
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);

	// 스탯 초기화
	MaxHealth = 100.0f;
	CurrentHealth = MaxHealth;
	BaseDamage = 20.0f;
	FireRate = 0.15f;
	MaxAmmo = 30;
	CurrentAmmo = MaxAmmo;

	// 초기 상태
	bIsFiring = false;
	bIsAiming = false;

	// 업그레이드 배율 초기화
	DamageMultiplier = 1.0f;
	FireRateMultiplier = 1.0f;
	HealthMultiplier = 1.0f;

	// 발소리 로드
	static ConstructorHelpers::FObjectFinder<USoundWave> FootstepSoundAsset(TEXT("/Game/Essential_Foosteps_SK/WAV/Concrete/Footstep_Concrete_Boots_Jog_2.Footstep_Concrete_Boots_Jog_2"));
	if (FootstepSoundAsset.Succeeded())
	{
		FootstepSound = FootstepSoundAsset.Object;
	}
	FootstepInterval = 0.3f; // 기본 발소리 간격 설정 (조절 가능)
	TimeSinceLastFootstep = 0.0f;
}

void ACPP_PlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	bUseControllerRotationYaw = true;
	GetCharacterMovement()->bOrientRotationToMovement = false;
    
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (PC)
	{
		PC->SetInputMode(FInputModeGameOnly());
		PC->bShowMouseCursor = false;
        
		// HUD 생성
		if (HUDWidgetClass)
		{
			HUDWidget = CreateWidget<UCPP_HUDWidget>(PC, HUDWidgetClass);
			if (HUDWidget)
			{
				HUDWidget->AddToViewport();
			}
		}
	}
	
	// 스탯 로드 지연 (생성자 이후 확실히 실행)
	FTimerHandle LoadTimer;
	GetWorldTimerManager().SetTimer(LoadTimer, [this]()
	{
		if (UCPP_GameInstance* GI = Cast<UCPP_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld())))
		{
			if (GI->SavedMaxHealth > 100.0f || GI->SavedDamageMultiplier > 1.0f || GI->SavedMaxAmmo > 30)
			{
				GI->LoadPlayerStats(this);
			}
		}
	}, 0.1f, false);
}

void ACPP_PlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// 항상 컨트롤러 방향 바라보기
	if (!bIsAiming)
	{
		FRotator ControlRotation = GetControlRotation();
		SetActorRotation(FRotator(0, ControlRotation.Yaw, 0));
	}

	// 발소리 재생 로직
	if (GetCharacterMovement()->IsMovingOnGround() && GetCharacterMovement()->Velocity.SizeSquared() > KINDA_SMALL_NUMBER)
	{
		TimeSinceLastFootstep += DeltaTime;
		if (TimeSinceLastFootstep >= FootstepInterval)
		{
			if (FootstepSound)
			{
				UGameplayStatics::PlaySoundAtLocation(GetWorld(), FootstepSound, GetActorLocation(), 0.1f); // 볼륨을 0.5f로 조절
			}
			TimeSinceLastFootstep = 0.0f;
		}
	}
	else
	{
		TimeSinceLastFootstep = 0.0f; // 움직이지 않을 때는 타이머 리셋
	}
}

void ACPP_PlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// 이동
	PlayerInputComponent->BindAxis("MoveForward", this, &ACPP_PlayerCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &ACPP_PlayerCharacter::MoveRight);

	// 카메라
	PlayerInputComponent->BindAxis("Turn", this, &ACPP_PlayerCharacter::Turn);
	PlayerInputComponent->BindAxis("LookUp", this, &ACPP_PlayerCharacter::LookUp);

	// 액션
	PlayerInputComponent->BindAction("Fire", IE_Pressed, this, &ACPP_PlayerCharacter::StartFire);
	PlayerInputComponent->BindAction("Fire", IE_Released, this, &ACPP_PlayerCharacter::StopFire);
	PlayerInputComponent->BindAction("Reload", IE_Pressed, this, &ACPP_PlayerCharacter::Reload);
	PlayerInputComponent->BindAction("Aim", IE_Pressed, this, &ACPP_PlayerCharacter::StartAiming);
	PlayerInputComponent->BindAction("Aim", IE_Released, this, &ACPP_PlayerCharacter::StopAiming);
}

void ACPP_PlayerCharacter::MoveForward(float Value)
{
	if (Controller && Value != 0.0f)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(Direction, Value);
	}
}

void ACPP_PlayerCharacter::MoveRight(float Value)
{
	if (Controller && Value != 0.0f)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(Direction, Value);
	}
}

void ACPP_PlayerCharacter::Turn(float Value)
{
	AddControllerYawInput(Value);
}

void ACPP_PlayerCharacter::LookUp(float Value)
{
	AddControllerPitchInput(Value);
}

void ACPP_PlayerCharacter::StartFire()
{
	if (!bIsAiming) return;  // 조준 중일 때만 사격 가능
	
	// if (GEngine)
	// {
	// 	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("StartFire Called"));
	// }
    
	bIsFiring = true;
	Fire();
	GetWorldTimerManager().SetTimer(FireTimerHandle, this, &ACPP_PlayerCharacter::Fire, FireRate * FireRateMultiplier, true);
}

void ACPP_PlayerCharacter::StopFire()
{
	bIsFiring = false;
	GetWorldTimerManager().ClearTimer(FireTimerHandle);
}

void ACPP_PlayerCharacter::Fire()
{
	if (CurrentAmmo <= 0 || bIsReloading || !bIsAiming)
	{
		StopFire();
		return;
	}

	CurrentAmmo--;

	// 총구 위치
	FVector MuzzleLocation = GetMesh()->GetSocketLocation(MuzzleSocketName);

	// 사격 사운드 재생
	USoundWave* FireSound = Cast<USoundWave>(StaticLoadObject(USoundWave::StaticClass(), nullptr, TEXT("/Game/SoundEffects/laser-45816.laser-45816")));
	if (FireSound)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), FireSound, MuzzleLocation, 0.3f);
	}
    
	// 총구 화염 이펙트
	if (MuzzleFlash)
	{
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), MuzzleFlash, MuzzleLocation, GetActorRotation());
	}
	
	// 레이캐스트로 적 탐지
	FVector CameraLocation = FollowCamera->GetComponentLocation();
	FVector CameraForward = FollowCamera->GetForwardVector();
	FVector TraceStart = CameraLocation;
	FVector TraceEnd = TraceStart + (CameraForward * 10000.0f);

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	// 모든 아이템 무시
	TArray<AActor*> PickupItems;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ACPP_PickupItem::StaticClass(), PickupItems);
	for (AActor* Item : PickupItems)
	{
		QueryParams.AddIgnoredActor(Item);
	}
	
	bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, ECC_Visibility, QueryParams);

	FVector EndPoint = bHit ? HitResult.ImpactPoint : TraceEnd;

	// 총알 궤적
	if (BulletTracer)
	{
		FVector TracerStart = FollowCamera->GetComponentLocation() + (FollowCamera->GetForwardVector() * 800.0f);
		FVector Direction = (EndPoint - TracerStart).GetSafeNormal();
		float Distance = FVector::Dist(TracerStart, EndPoint);
    
		UParticleSystemComponent* TracerComp = UGameplayStatics::SpawnEmitterAtLocation(
			GetWorld(), 
			BulletTracer, 
			TracerStart,
			Direction.Rotation(),
			true,  // bAutoDestroy
			EPSCPoolMethod::AutoRelease
		);
    
		if (TracerComp)
		{
			TracerComp->SetWorldScale3D(FVector(1.0f));
        
			float Speed = 20000.0f;
			float Duration = Distance / Speed;
			
			// 이동 타이머 설정을 위해 공유 포인터와 타이머 핸들 준비
			TWeakObjectPtr<UParticleSystemComponent> WeakTracer = TracerComp;
			
			// 이동 타이머 (매 프레임 위치 업데이트)
			struct FTracerContext
			{
				FTimerHandle MoveTimer;
			};
			
			// 동적 할당된 컨텍스트를 사용하여 타이머 핸들을 공유
			TSharedPtr<FTracerContext> Context = MakeShareable(new FTracerContext());
			
			GetWorldTimerManager().SetTimer(Context->MoveTimer, [WeakTracer, Direction, Speed]()
			{
				if (WeakTracer.IsValid())
				{
					FVector NewLocation = WeakTracer->GetComponentLocation() + (Direction * Speed * 0.01f);
					WeakTracer->SetWorldLocation(NewLocation);
				}
			}, 0.01f, true);
			
			// 소멸 타이머 (도착 시 제거)
			FTimerHandle DestroyTimer;
			GetWorldTimerManager().SetTimer(DestroyTimer, [WeakTracer, Context]()
			{
				if (WeakTracer.IsValid())
				{
					WeakTracer->DestroyComponent();
				}
				
				// 컨텍스트가 살아있다면 타이머 해제
				if (WeakTracer.IsValid())
				{
					UWorld* World = WeakTracer->GetWorld();
					if (World)
					{
						World->GetTimerManager().ClearTimer(Context->MoveTimer);
					}
				}
			}, Duration, false);
		}
	}
	
	if (bHit)
	{
		AActor* HitActor = HitResult.GetActor();
		if (HitActor)
		{
			// 거리 계산
			float Distance = FVector::Dist(GetActorLocation(), HitResult.ImpactPoint);
        
			// 거리에 따른 데미지 배율 계산
			float DistanceMultiplier = 1.0f;
			if (Distance > MaxDamageRange)
			{
				// MaxDamageRange ~ MinDamageRange 사이에서 선형 감소
				float Alpha = FMath::Clamp((Distance - MaxDamageRange) / (MinDamageRange - MaxDamageRange), 0.0f, 1.0f);
				DistanceMultiplier = FMath::Lerp(1.0f, MinDamageMultiplier, Alpha);
			}
        
			float DamageDealt = BaseDamage * DamageMultiplier * DistanceMultiplier;
			UGameplayStatics::ApplyDamage(HitActor, DamageDealt, GetController(), this, UDamageType::StaticClass());

			// 적 명중 사운드 재생
			USoundWave* HitImpactSound = Cast<USoundWave>(StaticLoadObject(USoundWave::StaticClass(), nullptr, TEXT("/Game/SoundEffects/bulletimpact3-442719.bulletimpact3-442719")));
			if (HitImpactSound)
			{
				UGameplayStatics::PlaySoundAtLocation(GetWorld(), HitImpactSound, HitResult.ImpactPoint, 0.1f);
			}
        
			// 피해량 기록
			if (UCPP_GameInstance* GI = Cast<UCPP_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld())))
			{
				GI->AddDamageDealt(DamageDealt);
			}
		}
	}

	// 디버그 라인
	// DrawDebugLine(GetWorld(), TraceStart, TraceEnd, FColor::Red, false, 0.5f, 0, 1.0f);
	
	if (FireMontage)
	{
		PlayAnimMontage(FireMontage, 1.0f);
	}
}

void ACPP_PlayerCharacter::Reload()
{
	if (bIsReloading || CurrentAmmo == MaxAmmo) return;
    
	bIsReloading = true;
	StopFire();

	// 장전 사운드 재생
	USoundWave* ReloadSound = Cast<USoundWave>(StaticLoadObject(USoundWave::StaticClass(), nullptr, TEXT("/Script/Engine.SoundWave'/Game/SoundEffects/charge-up-sound-effect-447383.charge-up-sound-effect-447383'")));
	if (ReloadSound)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), ReloadSound, GetActorLocation(), 0.3f);
	}
    
	if (ReloadMontage)
	{
		float Duration = PlayAnimMontage(ReloadMontage);
		GetWorldTimerManager().SetTimer(ReloadTimerHandle, [this]()
		{
			CurrentAmmo = MaxAmmo;
			bIsReloading = false;
		}, Duration, false);
	}
	else
	{
		CurrentAmmo = MaxAmmo;
		bIsReloading = false;
	}
}

void ACPP_PlayerCharacter::StartAiming()
{
	bIsAiming = true;
	CameraBoom->TargetArmLength = 200.0f;
	
	// 크로스헤어 표시
	if (HUDWidget)
	{
		HUDWidget->SetCrosshairVisibility(true);
	}
}

void ACPP_PlayerCharacter::StopAiming()
{
	bIsAiming = false;
	CameraBoom->TargetArmLength = 300.0f;
	
	// 크로스헤어 숨김
	if (HUDWidget)
	{
		HUDWidget->SetCrosshairVisibility(false);
	}
}

float ACPP_PlayerCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
	AController* EventInstigator, AActor* DamageCauser)
{
	if (bIsDead) return 0.0f;
	
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    
	CurrentHealth -= ActualDamage;
    
	// if (GEngine)
	// {
	// 	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, 
	// 		FString::Printf(TEXT("Player Hit! Damage: %.1f, Health: %.1f"), ActualDamage, CurrentHealth));
	// }
    
	// 피격 이펙트
	if (HitEffect)
	{
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), HitEffect, GetActorLocation() + FVector(0, 0, 50));
	}

	// 피격 사운드 (타격음) - 항상 재생
	USoundWave* ImpactSound = Cast<USoundWave>(StaticLoadObject(USoundWave::StaticClass(), nullptr, TEXT("/Game/SoundEffects/bulletimpact2-442718.bulletimpact2-442718")));
	if (ImpactSound)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), ImpactSound, GetActorLocation(), 0.2f);
	}

	// 피격 음성 (비명) - 살아있을 때만 재생 (죽을 때는 사망 음성이 나오므로)
	if (CurrentHealth > 0.0f)
	{
		USoundWave* PainVoice = Cast<USoundWave>(StaticLoadObject(USoundWave::StaticClass(), nullptr, TEXT("/Game/SoundEffects/ouchmp3-14591.ouchmp3-14591")));
		if (PainVoice)
		{
			UGameplayStatics::PlaySoundAtLocation(GetWorld(), PainVoice, GetActorLocation(), 0.3f);
		}
	}
	
	if (CurrentHealth <= 0.0f)
	{
		CurrentHealth = 0.0f;
		bIsDead = true;
		OnDeath();
	}
	else
	{
		// 피격 애니메이션
		if (HitReactMontage)
		{
			PlayAnimMontage(HitReactMontage);
		}
	}
    
	return ActualDamage;
}

void ACPP_PlayerCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(FireTimerHandle);
	GetWorldTimerManager().ClearTimer(DeathTimer);
	GetWorldTimerManager().ClearTimer(TracerMoveTimer);
	GetWorldTimerManager().ClearTimer(TracerDestroyTimer);
    
	Super::EndPlay(EndPlayReason);
}

void ACPP_PlayerCharacter::Jump()
{
	Super::Jump();
	
	if (JumpMontage)
	{
		PlayAnimMontage(JumpMontage);
	}
}

void ACPP_PlayerCharacter::RemoveHUD()
{
	// 관리 중인 HUD 변수 정리
	if (HUDWidget)
	{
		HUDWidget->SetVisibility(ESlateVisibility::Hidden);
		HUDWidget->RemoveFromParent();
		HUDWidget = nullptr;
	}

	// 혹시 블루프린트에서 별도로 생성된 HUD가 있을 수 있으므로, 해당 클래스의 모든 위젯을 찾아 제거
	if (HUDWidgetClass)
	{
		TArray<UUserWidget*> FoundWidgets;
		UWidgetBlueprintLibrary::GetAllWidgetsOfClass(GetWorld(), FoundWidgets, HUDWidgetClass, false);

		for (UUserWidget* Widget : FoundWidgets)
		{
			if (Widget)
			{
				Widget->SetVisibility(ESlateVisibility::Hidden);
				Widget->RemoveFromParent();
			}
		}
	}
}

void ACPP_PlayerCharacter::OnDeath()
{
	// HUD 숨기기
	RemoveHUD();
	
	// if (GEngine)
	// {
	// 	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("OnDeath Called"));
	// }

	// 사망 사운드 재생
	USoundWave* DeathSound = Cast<USoundWave>(StaticLoadObject(USoundWave::StaticClass(), nullptr, TEXT("/Game/SoundEffects/male-death-sound-128357.male-death-sound-128357")));
	if (DeathSound)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), DeathSound, GetActorLocation(), 0.3f);
	}
	
	// 사격 정지
	StopFire();
    
	// 모든 몽타주 정지
	StopAnimMontage(nullptr);
	
	// 입력 비활성화
	APlayerController* PC = Cast<APlayerController>(GetController());
	DisableInput(Cast<APlayerController>(GetController()));
    
	// 사망 몽타주
	if (DeathMontage)
	{
		float Duration = PlayAnimMontage(DeathMontage);
       
		GetWorldTimerManager().SetTimer(DeathTimer, [this, PC]()
		{
			GetMesh()->bPauseAnims = true;
           
			UCPP_GameInstance* GI = Cast<UCPP_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
            
			// 마지막 라운드면 GameEnd, 아니면 GameOver
			TSubclassOf<UUserWidget> WidgetClass = nullptr;
			if (GI && GI->bIsLastRound)
			{
				WidgetClass = GameEndWidgetClass;
			}
			else
			{
				WidgetClass = GameOverWidgetClass;
			}
            
			if (WidgetClass && PC)
			{
				UUserWidget* Widget = CreateWidget<UUserWidget>(PC, WidgetClass);
				if (Widget)
				{
					Widget->AddToViewport();
					PC->bShowMouseCursor = true;
					PC->SetInputMode(FInputModeUIOnly());
				}
			}
		}, Duration - 0.2f, false);
	}
    
	// 게임오버 호출
	if (UCPP_GameInstance* GI = Cast<UCPP_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld())))
	{
		GI->GameOver();
	}
}
