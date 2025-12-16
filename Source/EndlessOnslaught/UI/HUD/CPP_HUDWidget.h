#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CPP_HUDWidget.generated.h"

UCLASS()
class ENDLESSONSLAUGHT_API UCPP_HUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	class UProgressBar* HealthBar;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* HealthText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* AmmoText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* RoundText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* TimeText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* KillText;
	
	UPROPERTY(meta = (BindWidget))
	class UImage* CrosshairImage;

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void SetCrosshairVisibility(bool bVisible);
	
	UFUNCTION(BlueprintCallable, Category = "HUD")
	void HideHUD();

private:
	void UpdateHUD();
};