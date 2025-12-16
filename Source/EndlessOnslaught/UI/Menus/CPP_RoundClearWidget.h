#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CPP_RoundClearWidget.generated.h"

UCLASS()
class ENDLESSONSLAUGHT_API UCPP_RoundClearWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* RoundClearText;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* AmmoBoxText;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* MedkitText;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* CanteenText;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* KnifeText;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* GrenadeText;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* DamageMultiplierText;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* MaxHealthText;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* MaxAmmoText;

    UFUNCTION(BlueprintCallable, Category = "Round")
    void NextRound();
    
    UPROPERTY(meta = (BindWidget))
    class UTextBlock* RoundScoreText;
};