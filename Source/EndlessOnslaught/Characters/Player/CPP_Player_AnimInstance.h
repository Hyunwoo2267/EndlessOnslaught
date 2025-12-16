#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "CPP_Player_AnimInstance.generated.h"

UCLASS()
class ENDLESSONSLAUGHT_API UCPP_Player_AnimInstance : public UAnimInstance
{
    GENERATED_BODY()

public:
    virtual void NativeUpdateAnimation(float DeltaSeconds) override;

    UPROPERTY(BlueprintReadOnly, Category = "Movement")
    float Speed = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Movement")
    float Direction = 0.0f;
    
    UPROPERTY(BlueprintReadOnly, Category = "Movement")
    float Forward = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Combat")
    bool bIsFiring = false;

    UPROPERTY(BlueprintReadOnly, Category = "Combat")
    bool bIsAiming = false;
    
    UPROPERTY(BlueprintReadOnly, Category = "Combat")
    float AimYaw = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Combat")
    float AimPitch = 0.0f;
};