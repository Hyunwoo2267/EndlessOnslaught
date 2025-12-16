// CPP_EnemyAIController.cpp
#include "CPP_EnemyAIController.h"


#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "EndlessOnslaught/Characters/Enemy/CPP_EnemyCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"

ACPP_EnemyAIController::ACPP_EnemyAIController()
{
	PrimaryActorTick.bCanEverTick = true;
	DetectionRange = 2000.0f;
}

void ACPP_EnemyAIController::BeginPlay()
{
	Super::BeginPlay();

	if (BehaviorTree)
	{
		RunBehaviorTree(BehaviorTree);
	}
}

void ACPP_EnemyAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	ChasePlayer();
}

void ACPP_EnemyAIController::ChasePlayer()
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	ACPP_EnemyCharacter* Enemy = Cast<ACPP_EnemyCharacter>(GetPawn());
    
	if (!PlayerPawn || !Enemy || Enemy->bIsDead)
		return;
    
	float Distance = FVector::Dist(GetPawn()->GetActorLocation(), PlayerPawn->GetActorLocation());
    
	if (Distance <= Enemy->AttackRange)
	{
		// 사거리 내 → 멈추고 공격
		StopMovement();
        
		FVector Direction = PlayerPawn->GetActorLocation() - GetPawn()->GetActorLocation();
		Direction.Z = 0.0f;
		GetPawn()->SetActorRotation(Direction.Rotation());
        
		Enemy->AttackPlayer();
	}
	else
	{
		// 사거리 밖 → 추적
		MoveToActor(PlayerPawn, Enemy->AttackRange * 0.8f);
	}
}