// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/BattleUI.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/ScrollBox.h"
#include "Components/ProgressBar.h"
#include "Engine/Texture2D.h"
#include "UI/ItemSlotUI.h"
#include "Actor/PlayerActor.h"
#include "Manager/ItemManager.h"
#include "TimerManager.h"

/// <summary>
/// プレイヤーのHPテキストを更新処理関数
/// </summary>
/// <param name="_CurrentHP"></param>
/// <param name="_MaxHP"></param>
void UBattleUI::UpdatePlayerHP(int32 _CurrentHP, int32 _MaxHP)
{
	//最大HPチェック
	if (_MaxHP <= 0)
		return;

	//HP割合計算
	float l_HPPercent = FMath::Clamp(
		static_cast<float>(_CurrentHP) / static_cast<float>(_MaxHP),
		0.0f,
		Constant::m_NORMARIZE_BAR
	);

	//HPバーの更新
	if (m_PlayerHPBar)
		m_PlayerHPBar->SetPercent(l_HPPercent);

	if (m_PlayerHPText)
		m_PlayerHPText->SetText(
			FText::FromString(
				FString::Printf(TEXT("PlayerHP : %d/%d"),
					_CurrentHP, _MaxHP))
		);
}

/// <summary>
/// 敵のHPテキストを更新処理関数
/// </summary>
/// <param name="_CurrentHP"></param>
/// <param name="_MaxHP"></param>
void UBattleUI::UpdateEnemyHP(int32 _CurrentHP, int32 _MaxHP)
{
	if (m_EnemyHPText)
		m_EnemyHPText->SetText(
			FText::FromString(
				FString::Printf(TEXT("EnemyHP : %d/%d"),
					_CurrentHP, _MaxHP))
		);
}

/// <summary>
/// サイコロの値を更新処理関数
/// </summary>
/// <param name="_CurrentHP"></param>
/// <param name="_MaxHP"></param>
void UBattleUI::UpdateDiceValue(int32 _DiceValue)
{
	StartDiceRoll(_DiceValue);
}

/// <summary>
/// コインの値を更新処理関数
/// </summary>
/// <param name="_CurrentHP"></param>
/// <param name="_MaxHP"></param>
void UBattleUI::UpdateCoinValue(int32 _CoinValue)
{
	if (m_CoinValueText)
		m_CoinValueText->SetText(
			FText::FromString(
				FString::Printf(TEXT("Coin : %d"),
					_CoinValue))
		);
}
/// <summary>
/// ターンを更新処理関数
/// </summary>
/// <param name="_CurrentHP"></param>
/// <param name="_MaxHP"></param>
void UBattleUI::UpdateTurn(const FText& _TurnText)
{
	if(m_TurnText)
	   m_TurnText->SetText(_TurnText);
}

/// <summary>
/// 勝敗の更新処理関数
/// </summary>
/// <param name="_CurrentHP"></param>
/// <param name="_MaxHP"></param>
void UBattleUI::UpdateResult(const FText& _Result)
{
	if (m_ResultText)
		m_ResultText->SetText(_Result);
}

/// <summary>
/// 敵の行動更新処理
/// </summary>
/// <param name="_EnemyAction"></param>
void UBattleUI::UpdateEnemyAction(const FText& _EnemyAction)
{
	if (m_EnemyActionText)
		m_EnemyActionText->SetText(_EnemyAction);
}

/// <summary>
/// 行動UIボタンの制御関数
/// </summary>
/// <param name="_IsEnable"></param>
void UBattleUI::ControlActionButtons(bool _IsEnable)
{
	if (m_ButtonAttack)
		m_ButtonAttack->SetIsEnabled(_IsEnable);

	if (m_ButtonDefense)
		m_ButtonDefense->SetIsEnabled(_IsEnable);
}

/// <summary>
/// ベットUIボタンの制御関数
/// </summary>
/// <param name="_IsEnable"></param>
void UBattleUI::ControlBetlButtons(bool _IsEnable)
{
	if (m_ButtonBet)
		m_ButtonBet->SetIsEnabled(_IsEnable);

	if (m_ButtonNotBet)
		m_ButtonNotBet->SetIsEnabled(_IsEnable);
}

/// <summary>
/// サイコロの振りはじめ関数
/// </summary>
/// <param name="_DiceValue"></param>
void UBattleUI::StartDiceRoll(int32 _DiceValue)
{
	if (!m_DiceImage || !GetWorld())
		return;

	//前回の演出がある場合停止
	GetWorld()->GetTimerManager().ClearTimer(m_DiceRollTimer);

    //最終出目を保存
	m_FinalDiceValue = FMath::Clamp(
		_DiceValue, Constant::m_MIN_DICE,
		Constant::m_MAX_DICE);

	//初期化
	m_DiceRollCount = 0;

	//回転角度をリセット
	m_DiceImage->SetRenderTransformAngle(0.0f);

	//タイマー開始
	GetWorld()->GetTimerManager().SetTimer(
		m_DiceRollTimer,
		this,
		&UBattleUI::UpdateDiceRoll,
		m_DICE_ROLL_TIME,
		true
	);
}

/// <summary>
/// サイコロのアニメーション
/// </summary>
void UBattleUI::UpdateDiceRoll()
{
	if (!m_DiceImage || !GetWorld())
		return;

	m_DiceRollCount++;

	//回転中はランダムな目を出す
	if (m_DiceRollCount < m_DICE_ANIM_TIME)
	{
		int32 l_RandomValue = FMath::RandRange(Constant::m_MIN_DICE, Constant::m_MAX_DICE);

		SetDiceImage(l_RandomValue);

		//画像を回転
		float l_Angle = m_DiceRollCount * m_DICE_ANIM_ANGLE;

		m_DiceImage->SetRenderTransformAngle(l_Angle);
	}
	else
	{
		//タイマー停止
		GetWorld()->GetTimerManager().ClearTimer(m_DiceRollTimer);

		//最終的な出目を表示
		SetDiceImage(m_FinalDiceValue);

		//回転を戻す
		m_DiceImage->SetRenderTransformAngle(0.0f);
	
	}
}

/// <summary>
/// サイコロの画像セット関数
/// </summary>
/// <param name="_DiceValue"></param>
void UBattleUI::SetDiceImage(int32 _DiceValue)
{
	if (!m_DiceImage)
		return;

	//出目の範囲チェック
	if (_DiceValue < Constant::m_MIN_DICE || _DiceValue > Constant::m_MAX_DICE)
		return;

	//テクスチャーの配列要素数チェック
	if (m_DiceTextures.Num() < Constant::m_MAX_DICE)
		return;

	UTexture2D* l_Texture = m_DiceTextures[_DiceValue - m_DICE_VALUE_ADJUSTMENT];

	if (!l_Texture)
		return;
	m_DiceImage->SetBrushFromTexture(l_Texture);
}

/// <summary>
/// サイコロ回転ストップ関数
/// </summary>
void UBattleUI::StopDiceRoll()
{
	if (GetWorld())
		GetWorld()->GetTimerManager().
		ClearTimer(m_DiceRollTimer);

	//回転リセット
	if (m_DiceImage)
		m_DiceImage->SetRenderTransformAngle(0.0f);
}

/// <summary>
///	アイテムインベントリー初期化
/// </summary>
/// <param name="_Player"></param>
void UBattleUI::InitItemInventory(APlayerActor* _Player)
{
	if (!_Player || !m_ItemScrollBox)
		return;

	m_Player = _Player;

	UpdateItemInventory();
}

/// <summary>
/// アイテムインベントリーの更新関数
/// </summary>
void UBattleUI::UpdateItemInventory()
{
	UE_LOG(LogTemp, Warning, TEXT("UpdateItemInventory Called"));

	if (!m_Player)
	{
		UE_LOG(LogTemp, Error, TEXT("Player is NULL"));
		return;
	}

	if (!m_ItemScrollBox)
	{
		UE_LOG(LogTemp, Error, TEXT("ItemScrollBox is NULL"));
		return;
	}

	if (!m_ItemSlotClass)
	{
		UE_LOG(LogTemp, Error, TEXT("ItemSlotClass is NULL"));
		return;
	}

	UItemManager* l_ItemManager =
		m_Player->GetItemInventory();

	if (!l_ItemManager)
	{
		UE_LOG(LogTemp, Error, TEXT("ItemManager is NULL"));
		return;
	}

	/*const TArray<FCItemInventInf>& l_ItemList =
		l_ItemManager->GetItemList();*/

	/*UE_LOG(LogTemp, Warning,
		TEXT("ItemList Num : %d"), l_ItemList.Num());

	m_ItemScrollBox->ClearChildren();

	for (const FCItemInventInf& l_ItemInfo : l_ItemList)
	{
		if (!l_ItemInfo.s_ItemData || l_ItemInfo.s_ItemNum <= 0)
			continue;

		UItemSlotUI* l_ItemSlot =
			CreateWidget<UItemSlotUI>(
				GetOwningPlayer(),
				m_ItemSlotClass
			);

		if (!l_ItemSlot)
		{
			UE_LOG(LogTemp, Error, TEXT("ItemSlot Create Failed"));
			continue;
		}

		l_ItemSlot->InitItem(
			l_ItemInfo.s_ItemData,
			l_ItemInfo.s_ItemNum,
			m_Player
		);

		m_ItemScrollBox->AddChild(l_ItemSlot);

		UE_LOG(LogTemp, Warning, TEXT("ItemSlot Added"));
	}*/

}