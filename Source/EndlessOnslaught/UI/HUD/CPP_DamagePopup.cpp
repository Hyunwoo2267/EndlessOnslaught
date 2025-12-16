#include "CPP_DamagePopup.h"
#include "Components/TextBlock.h"

void UCPP_DamagePopup::NativeConstruct()
{
    Super::NativeConstruct();

    // 애니메이션 재생
    if (PopupAnim)
    {
        PlayAnimation(PopupAnim);
    }

    // 1초 후 자동 제거
    if (GetWorld())
    {
        GetWorld()->GetTimerManager().SetTimer(DestroyTimer, FTimerDelegate::CreateWeakLambda(this, [this]()
            {
                RemoveFromParent();
            }), 1.0f, false);
    }
}

void UCPP_DamagePopup::NativeDestruct()
{
    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(DestroyTimer);
    }

    Super::NativeDestruct();
}

void UCPP_DamagePopup::SetDamage(float Damage)
{
    if (DamageText)
    {
        DamageText->SetText(FText::FromString(FString::Printf(TEXT("%.0f"), Damage)));
    }
}