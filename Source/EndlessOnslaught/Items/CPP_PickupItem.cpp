#include "CPP_PickupItem.h"
#include "EndlessOnslaught/Characters/Player/CPP_PlayerCharacter.h"
#include "EndlessOnslaught/Characters/Enemy/CPP_EnemyCharacter.h"
#include "EndlessOnslaught/Game/CPP_GameInstance.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/PointLightComponent.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"

ACPP_PickupItem::ACPP_PickupItem()
{
    PrimaryActorTick.bCanEverTick = true;

    // 콜리전 컴포넌트
    CollisionComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CollisionComponent"));
    CollisionComponent->InitCapsuleSize(50.0f, 50.0f);
    CollisionComponent->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
    CollisionComponent->SetGenerateOverlapEvents(true);
    
    // Visibility 채널 무시 (레이트레이스 관통)
    CollisionComponent->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);
    
    RootComponent = CollisionComponent;

    // 메시 컴포넌트
    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    MeshComponent->SetupAttachment(RootComponent);
    MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	// 외곽선 효과를 위한 CustomDepth 설정 (포스트 프로세스 필요 시 작동)
	MeshComponent->SetRenderCustomDepth(true);

	// 아이템 라이트 컴포넌트
	ItemLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("ItemLight"));
	ItemLight->SetupAttachment(RootComponent);
	ItemLight->SetIntensity(3000.0f);
	ItemLight->SetAttenuationRadius(300.0f);
	ItemLight->SetCastShadows(false);

    // 스태틱 메시 로드 (경로는 실제 프로젝트에 맞게 수정)
    static ConstructorHelpers::FObjectFinder<UStaticMesh> AmmoAsset(TEXT("/Script/Engine.StaticMesh'/Game/alstra_infinite/PolyPack-Starter/Shooter-Essentials/Meshes/Props/Bullets/SM_Bullet_50Cal_V1_Belt.SM_Bullet_50Cal_V1_Belt'"));
    if (AmmoAsset.Succeeded()) AmmoMesh = AmmoAsset.Object;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MedkitAsset(TEXT("/Script/Engine.StaticMesh'/Game/alstra_infinite/PolyPack-Starter/Shooter-Essentials/Meshes/Props/SM_MedKitV1.SM_MedKitV1'"));
    if (MedkitAsset.Succeeded()) MedkitMesh = MedkitAsset.Object;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CanteenAsset(TEXT("/Script/Engine.StaticMesh'/Game/alstra_infinite/PolyPack-Starter/Shooter-Essentials/Meshes/Props/SM_CanteenV1.SM_CanteenV1'"));
    if (CanteenAsset.Succeeded()) CanteenMesh = CanteenAsset.Object;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> KnifeAsset(TEXT("/Script/Engine.StaticMesh'/Game/alstra_infinite/PolyPack-Starter/Shooter-Essentials/Meshes/Props/SM_CombatKnifeV1.SM_CombatKnifeV1'"));
    if (KnifeAsset.Succeeded()) KnifeMesh = KnifeAsset.Object;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> GrenadeAsset(TEXT("/Script/Engine.StaticMesh'/Game/alstra_infinite/PolyPack-Starter/Shooter-Essentials/Meshes/Props/SM_FuelBarrelV1.SM_FuelBarrelV1'"));
    if (GrenadeAsset.Succeeded()) GrenadeMesh = GrenadeAsset.Object;
}

void ACPP_PickupItem::BeginPlay()
{
    Super::BeginPlay();
    
    StartLocation = GetActorLocation();
    
    CollisionComponent->OnComponentBeginOverlap.AddDynamic(this, &ACPP_PickupItem::OnOverlapBegin);
}

void ACPP_PickupItem::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 플로팅 효과
    RunningTime += DeltaTime;
    float DeltaHeight = FMath::Sin(RunningTime * FloatSpeed) * FloatHeight;
    FVector NewLocation = StartLocation + FVector(0, 0, DeltaHeight + 30.0f);
    SetActorLocation(NewLocation);

    // 회전 효과
    AddActorLocalRotation(FRotator(0, DeltaTime * 90.0f, 0));
}

void ACPP_PickupItem::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    // 플레이어만 픽업 가능
    ACPP_PlayerCharacter* Player = Cast<ACPP_PlayerCharacter>(OtherActor);
    if (Player)
    {
        ApplyItemEffect(Player);

		// 아이템 픽업 사운드 재생
		USoundWave* PickupSound = Cast<USoundWave>(StaticLoadObject(USoundWave::StaticClass(), nullptr, TEXT("/Game/SoundEffects/drop-or-pickup-item-1-387916.drop-or-pickup-item-1-387916")));
		if (PickupSound)
		{
			UGameplayStatics::PlaySoundAtLocation(GetWorld(), PickupSound, GetActorLocation());
		}
        Destroy();
    }
}

void ACPP_PickupItem::SetItemType(EItemType NewType)
{
    ItemType = NewType;

    UStaticMesh* SelectedMesh = nullptr;
    FVector MeshScale = FVector(1.0f);  // 기본 스케일
	FLinearColor LightColor = FLinearColor::White;
    
    switch (ItemType)
    {
    case EItemType::AmmoBox:
        SelectedMesh = AmmoMesh;
        MeshScale = FVector(3.0f);  // 3배
    	LightColor = FLinearColor(1.0f, 0.8f, 0.0f); // 노란색
        break;
    case EItemType::Medkit:
        SelectedMesh = MedkitMesh;
        MeshScale = FVector(2.0f);  // 2배
    	LightColor = FLinearColor(0.0f, 1.0f, 0.0f); // 초록색
        break;
    case EItemType::Canteen:
        SelectedMesh = CanteenMesh;
        MeshScale = FVector(3.0f);  // 3배
    	LightColor = FLinearColor(0.0f, 0.5f, 1.0f); // 파란색
        break;
    case EItemType::Knife:
        SelectedMesh = KnifeMesh;
        MeshScale = FVector(3.0f);  // 3배
    	LightColor = FLinearColor(1.0f, 0.0f, 0.0f); // 빨간색
        break;
    case EItemType::Grenade:
        SelectedMesh = GrenadeMesh;
    	LightColor = FLinearColor(1.0f, 0.5f, 0.0f); // 주황색
        break;
    }

    if (SelectedMesh && MeshComponent)
    {
        MeshComponent->SetStaticMesh(SelectedMesh);
        MeshComponent->SetWorldScale3D(MeshScale);
    }

	if (ItemLight)
	{
		ItemLight->SetLightColor(LightColor);
	}
}

void ACPP_PickupItem::ApplyItemEffect(ACPP_PlayerCharacter* Player)
{
    if (!Player) return;

    // 아이템 수집 기록
    if (UCPP_GameInstance* GI = Cast<UCPP_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld())))
    {
        GI->AddItemPickup(ItemType);
        GI->AddItemScore();

    }
    
    switch (ItemType)
    {
    case EItemType::AmmoBox:
        // 최대 탄약 수 증가
        Player->MaxAmmo += 10;
        Player->CurrentAmmo = Player->MaxAmmo;
        break;

    case EItemType::Medkit:
        // 체력 회복
        Player->CurrentHealth = FMath::Min(Player->CurrentHealth + 50.0f, Player->MaxHealth);
        break;

    case EItemType::Canteen:
        // 최대 체력 증가
        Player->MaxHealth += 25.0f;
        Player->CurrentHealth += 25.0f;
        break;

    case EItemType::Knife:
        // 공격력 증가
        Player->DamageMultiplier += 0.2f;
        break;

    case EItemType::Grenade:
        // 폭발 사운드 재생
		USoundWave* ExplosionSound = Cast<USoundWave>(StaticLoadObject(USoundWave::StaticClass(), nullptr, TEXT("/Game/SoundEffects/explosion-312361.explosion-312361")));
		if (ExplosionSound)
		{
			UGameplayStatics::PlaySoundAtLocation(GetWorld(), ExplosionSound, Player->GetActorLocation(), 0.4f);
		}

        // 전체 폭발 피해
        for (TActorIterator<ACPP_EnemyCharacter> It(GetWorld()); It; ++It)
        {
            ACPP_EnemyCharacter* Enemy = *It;
            if (Enemy && !Enemy->bIsDead)
            {
                // 폭발 이펙트
                if (GrenadeExplosionEffect)
                {
                    UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), GrenadeExplosionEffect, Enemy->GetActorLocation());
                }
                
                // 데미지 (난이도 스케일링 고려)
                float GrenadeDamage = 50.0f * Player->DamageMultiplier;
                UGameplayStatics::ApplyDamage(Enemy, GrenadeDamage, Player->GetController(), Player, UDamageType::StaticClass());
            }
        }
        break;
    }
}