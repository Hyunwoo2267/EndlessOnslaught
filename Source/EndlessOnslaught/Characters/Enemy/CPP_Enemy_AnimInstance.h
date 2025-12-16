#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "CPP_Enemy_AnimInstance.generated.h"

UCLASS()
class ENDLESSONSLAUGHT_API UCPP_Enemy_AnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	UPROPERTY(BlueprintReadWrite, Category = "Movement")
	float Speed = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	float Direction = 0.0f;
};