// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Other/Constant.h"
#include "BattleUI.generated.h"

class UTextBlock;
class UImage;
class UTexter2D;
class UScrollBox;
class UProgressBar;
class UItemSlotUI;
class APlayerActor;

/**
 * 
 */
UCLASS()
class GAMBLING_HERO_API UBattleUI : public UUserWidget
{
	GENERATED_BODY()
protected:
	//UMGのTextBlockとC++を接続
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> m_PlayerHPText;
	//プレイヤーのHPバー
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> m_PlayerHPBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> m_EnemyHPText;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> m_CoinValueText;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> m_TurnText;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> m_ResultText;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> m_EnemyActionText;
	//サイコロの画像
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage>m_DiceImage;
	//サイコロの1～6の画像
	UPROPERTY(EditDefaultsOnly,Category = "Dice")
	TArray<TObjectPtr<UTexture2D>> m_DiceTextures;
	//サイコ演出用
	FTimerHandle m_DiceRollTimer;
	//UMGのボタンとc++の接続
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> m_ButtonAttack;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> m_ButtonDefense;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> m_ButtonBet;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> m_ButtonNotBet;
	//アイテムインベントリ
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> m_ItemScrollBox;
	//アイテム枠widget
	UPROPERTY(EditDefaultsOnly,Category = "Item")
	TSubclassOf<UItemSlotUI> m_ItemSlotClass;

private:
	int32 m_DiceRollCount{ 0 };
	int32 m_FinalDiceValue{ 0 };
	const float m_DICE_ROLL_TIME{ 0.08f };
	const int32 m_DICE_VALUE_ADJUSTMENT{ 1 };
	const int32 m_DICE_ANIM_TIME{ 12 };
	const float m_DICE_ANIM_ANGLE{ 90.0f };
	//インベントリを表示するプレイヤー
	UPROPERTY()
	TObjectPtr<APlayerActor> m_Player;

public:
	//プレイヤーHP更新関数
	UFUNCTION(BlueprintCallable,Category = "Battle_UI")
	void UpdatePlayerHP(int32 _CurrentHP, int32 _MaxHP);
	//敵HP更新関数
	UFUNCTION(BlueprintCallable, Category = "Battle_UI")
	void UpdateEnemyHP(int32 _CurrentHP, int32 _MaxHP);
	//サイコロの数値更新関数
	UFUNCTION(BlueprintCallable,Category = "Battle_UI")
	void UpdateDiceValue(int32 _DiceValue);
	//コイン更新関数
	UFUNCTION(BlueprintCallable,Category = "Battle_UI")
	void UpdateCoinValue(int32 _CoinValue);
	//ターン更新関数
	UFUNCTION(BlueprintCallable,Category = "Battle_UI")
	void UpdateTurn(const FText& _TurnText);
	//戦闘結果更新関数
	UFUNCTION(BlueprintCallable,Category = "Battle_UI")
	void UpdateResult(const FText& _ResultText);
	//敵の行動更新関数
	UFUNCTION(BlueprintCallable,Category = "Battle_UI")
	void UpdateEnemyAction(const FText& _EnemyAction);
	//	行動ボタンの制御
	UFUNCTION(BlueprintCallable, Category = "Battle_UI")
	void ControlActionButtons(bool _IsEnabled);
	//	ベットボタンの制御
	UFUNCTION(BlueprintCallable,Category ="Battle_UI")
	void ControlBetlButtons(bool _IsEnabled);

	//サイコロ演出関数
	void StartDiceRoll(int32 _DiceValue);
	void UpdateDiceRoll();
	void SetDiceImage(int32 _DiceValue);
	UFUNCTION(BlueprintCallable,Category = "Battle_UI")
	void StopDiceRoll();

	//アイテムのスロット関数
	//初期化関数
	void InitItemInventory(APlayerActor* _Player);
	//アイテムインベントリー更新関数
	void UpdateItemInventory();
};
