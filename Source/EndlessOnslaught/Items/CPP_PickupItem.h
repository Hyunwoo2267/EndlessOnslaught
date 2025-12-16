#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CPP_PickupItem.generated.h"

UENUM(BlueprintType)
enum class EItemType : uint8
{
	AmmoBox UMETA(DisplayName = "Ammo Box"),
	Medkit UMETA(DisplayName = "Medkit"),
	Canteen UMETA(DisplayName = "Canteen"),
	Knife UMETA(DisplayName = "Knife"),
	Grenade UMETA(DisplayName = "Grenade")
};

UCLASS()
class ENDLESSONSLAUGHT_API ACPP_PickupItem : public AActor
{
	GENERATED_BODY()
    
public:    
	ACPP_PickupItem();

protected:
	virtual void BeginPlay() override;

public:    
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UStaticMeshComponent* MeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UCapsuleComponent* CollisionComponent;

	// 시인성 향상을 위한 포인트 라이트
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UPointLightComponent* ItemLight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	EItemType ItemType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	float FloatSpeed = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	float FloatHeight = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	class UParticleSystem* GrenadeExplosionEffect;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void ApplyItemEffect(class ACPP_PlayerCharacter* Player);
	void SetItemType(EItemType NewType);

private:
	FVector StartLocation;
	float RunningTime = 0.0f;

	// 스태틱 메시 참조
	UStaticMesh* AmmoMesh;
	UStaticMesh* MedkitMesh;
	UStaticMesh* CanteenMesh;
	UStaticMesh* KnifeMesh;
	UStaticMesh* GrenadeMesh;
};