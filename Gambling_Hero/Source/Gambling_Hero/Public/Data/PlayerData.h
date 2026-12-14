// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Data/DiceData.h"
#include "Data/ItemData.h"
#include "Other/Constant.h"
#include "PlayerData.generated.h"

//アイテム情報所持情報
USTRUCT(BlueprintType)
struct FCItemInventInf
{
    GENERATED_BODY()

    UPROPERTY()
    TObjectPtr<UItemData> s_ItemData{ nullptr };

    UPROPERTY()
    int32 s_ItemNum{0};
};

/**
 * 
 */
UCLASS(BlueprintType)
class GAMBLING_HERO_API UPlayerData : public UObject
{
	GENERATED_BODY()
	
protected:
    // 最大HP
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Player")
    int32 m_MaxHP{ 100 };

    // 現在HP
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Player")
    int32 m_CurrentHP{ 100 };

    // 所持金
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Player")
    int32 m_Coin{ 100 };

    //アイテム処理情報
    UPROPERTY()
    TArray<FCItemInventInf> m_ItemList;

    //サイコロ所持情報
    UPROPERTY()
    TArray<TObjectPtr<UDiceData>> m_DiceList;

    // 使用中のサイコロ
    UPROPERTY()
    TObjectPtr<UDiceData> m_UsingDice{ nullptr };


public:
    // 初期化
    void Initialize();

    // HP取得
    int32 GetCurrentHP() const { return m_CurrentHP; }
    int32 GetMaxHP() const { return m_MaxHP; }

    // 所持金取得
    int32 GetCoin() const { return m_Coin; }

    // HP変更
    void ChangeHP(int32 _Value);

    // 所持金変更
    void ChangeCoin(int32 _Value);

    // アイテム
    TArray<FCItemInventInf>& GetItemList() { return m_ItemList; }

    // サイコロ
    TArray<TObjectPtr<UDiceData>>& GetDiceList() { return m_DiceList; }

    UDiceData* GetUsingDice() const { return m_UsingDice; }
    void SetUsingDice(UDiceData* _Dice) { m_UsingDice = _Dice; }

};
