#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CPP_EnemyHealthBar.generated.h"

UCLASS()
class ENDLESSONSLAUGHT_API UCPP_EnemyHealthBar : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidget))
	class UProgressBar* HealthBar;

	UFUNCTION(BlueprintCallable, Category = "Health")
	void UpdateHealthBar(float Percent);
};