#include "CPP_RoundClearWidget.h"
#include "Components/TextBlock.h"
#include "EndlessOnslaught/Characters/Player/CPP_PlayerCharacter.h"
#include "EndlessOnslaught/Game/CPP_GameInstance.h"
#include "EndlessOnslaught/Game/CPP_GameMode.h"
#include "Kismet/GameplayStatics.h"

void UCPP_RoundClearWidget::NativeConstruct()
{
    Super::NativeConstruct();

    UCPP_GameInstance* GI = Cast<UCPP_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
    ACPP_PlayerCharacter* Player = Cast<ACPP_PlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));

    if (GI)
    {
        RoundClearText->SetText(FText::FromString(FString::Printf(TEXT("Round %d Clear!"), GI->CurrentRound)));

        AmmoBoxText->SetText(FText::FromString(FString::Printf(TEXT("%d"), GI->AmmoBoxCount)));
        MedkitText->SetText(FText::FromString(FString::Printf(TEXT("%d"), GI->MedkitCount)));
        CanteenText->SetText(FText::FromString(FString::Printf(TEXT("%d"), GI->CanteenCount)));
        KnifeText->SetText(FText::FromString(FString::Printf(TEXT("%d"), GI->KnifeCount)));
        GrenadeText->SetText(FText::FromString(FString::Printf(TEXT("%d"), GI->GrenadeCount)));
        RoundScoreText->SetText(FText::FromString(FString::Printf(TEXT("%d"), GI->CurrentScore)));
    }

    if (Player)
    {
        DamageMultiplierText->SetText(FText::FromString(FString::Printf(TEXT("%.0f%%"), Player->DamageMultiplier * 100.0f)));
        MaxHealthText->SetText(FText::FromString(FString::Printf(TEXT("%.0f"), Player->MaxHealth)));
        MaxAmmoText->SetText(FText::FromString(FString::Printf(TEXT("%d"), Player->MaxAmmo)));
    }
}

void UCPP_RoundClearWidget::NextRound()
{
    UCPP_GameInstance* GI = Cast<UCPP_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
    if (!GI) return;

    ACPP_PlayerCharacter* Player = Cast<ACPP_PlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
    if (Player)
    {
        GI->SavePlayerStats(Player);
        
        // if (GEngine)
        // {
        //     GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, 
        //         FString::Printf(TEXT("Saving: Damage=%.2f, Health=%.0f, Ammo=%d"), 
        //         Player->DamageMultiplier, Player->MaxHealth, Player->MaxAmmo));
        // }
    }
    
    GI->ResetRoundStats();
    
    FString NextMap;
    int32 Round = GI->CurrentRound;
    
    if (Round == 1)
    {
        NextMap = "Stage_Map_02";
    }
    else if (Round == 2)
    {
        NextMap = "Stage_Map_Last";
    }
    
    UGameplayStatics::OpenLevel(GetWorld(), FName(*NextMap));
}