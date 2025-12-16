#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CPP_GameEndWidget.generated.h"

UCLASS()
class ENDLESSONSLAUGHT_API UCPP_GameEndWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* TotalPlayTimeText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* LastRoundTimeText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* TotalKillsText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* TotalDamageText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* FinalDamageMultiplierText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* FinalMaxHealthText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* FinalMaxAmmoText;
	
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* TotalScoreText;

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void RestartGame();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void ReturnToMainMenu();
};