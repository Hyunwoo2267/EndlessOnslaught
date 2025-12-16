#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CPP_GameOverWidget.generated.h"

UCLASS()
class ENDLESSONSLAUGHT_API UCPP_GameOverWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* SurvivalTimeText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* KillsText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* DamageDealtText;
	
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* ScoreText;

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void RestartGame();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void ReturnToMainMenu();
};