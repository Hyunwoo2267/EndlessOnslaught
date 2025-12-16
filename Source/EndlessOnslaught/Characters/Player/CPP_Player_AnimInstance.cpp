#include "CPP_Player_AnimInstance.h"
#include "CPP_PlayerCharacter.h"

void UCPP_Player_AnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	APawn* Pawn = TryGetPawnOwner();
	if (IsValid(Pawn))
	{
		FVector Velocity = Pawn->GetVelocity();
        
		Speed = Velocity.Size() / 600.0f;
		Speed = FMath::Clamp(Speed, 0.0f, 1.0f);
        
		// 컨트롤러 기준으로 계산
		AController* Controller = Pawn->GetController();
		if (Controller)
		{
			FRotator ControlRotation = Controller->GetControlRotation();
			FRotator YawRotation(0, ControlRotation.Yaw, 0);
			FVector LocalVelocity = YawRotation.UnrotateVector(Velocity);
            
			// 앞뒤
			Direction = LocalVelocity.X / 600.0f;
			Direction = FMath::Clamp(Direction, -1.0f, 1.0f);
            
			// 좌우
			Forward = LocalVelocity.Y / 600.0f;
			Forward = FMath::Clamp(Forward, -1.0f, 1.0f);
		}
        
		// if (GEngine)
		// {
		// 	GEngine->AddOnScreenDebugMessage(-1, 0.0f, FColor::Cyan,
		// 		FString::Printf(TEXT("Dir: %.2f, Fwd: %.2f, Speed: %.2f"), Direction, Forward, Speed));
		// }
	}
	
	if (ACPP_PlayerCharacter* Player = Cast<ACPP_PlayerCharacter>(Pawn))
	{
		bIsFiring = Player->bIsFiring;
		bIsAiming = Player->bIsAiming;
    
		// Aim Offset 계산
		FRotator AimRotation = Player->GetBaseAimRotation();
		FRotator ActorRotation = Player->GetActorRotation();
		FRotator DeltaRotation = (AimRotation - ActorRotation).GetNormalized();
    
		AimYaw = FMath::Clamp(DeltaRotation.Yaw, -90.0f, 90.0f);
		AimPitch = FMath::Clamp(DeltaRotation.Pitch, -90.0f, 90.0f);
	}
}