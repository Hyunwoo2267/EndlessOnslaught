// CPP_EnemyAIController.h
#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "CPP_EnemyAIController.generated.h"

UCLASS()
class ENDLESSONSLAUGHT_API ACPP_EnemyAIController : public AAIController
{
	GENERATED_BODY()

public:
	ACPP_EnemyAIController();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	class UBehaviorTree* BehaviorTree;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float DetectionRange;

	void ChasePlayer();
};