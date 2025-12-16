#include "CPP_Enemy_AnimInstance.h"

void UCPP_Enemy_AnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	APawn* Pawn = TryGetPawnOwner();
	if (IsValid(Pawn))
	{
		FVector Velocity = Pawn->GetVelocity();
        
		// Speed: 0~1 정규화 (MaxWalkSpeed 360 기준)
		Speed = Velocity.Size() / 360.0f;
		Speed = FMath::Clamp(Speed, 0.0f, 1.0f);
        
		// Direction: -1~1 정규화
		FRotator ActorRotation = Pawn->GetActorRotation();
		FVector LocalVelocity = ActorRotation.UnrotateVector(Velocity);
		Direction = LocalVelocity.Y / 360.0f;
		Direction = FMath::Clamp(Direction, -1.0f, 1.0f);
	}
}