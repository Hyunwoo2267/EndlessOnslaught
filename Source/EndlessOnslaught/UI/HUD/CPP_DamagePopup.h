#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CPP_DamagePopup.generated.h"

UCLASS()
class ENDLESSONSLAUGHT_API UCPP_DamagePopup : public UUserWidget
{
    GENERATED_BODY()

public:
    UPROPERTY(meta = (BindWidget))
    class UTextBlock* DamageText;

    UPROPERTY(Transient, meta = (BindWidgetAnim))
    UWidgetAnimation* PopupAnim;

    UFUNCTION(BlueprintCallable, Category = "Damage")
    void SetDamage(float Damage);

protected:
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;

private:
    FTimerHandle DestroyTimer;
};