// Fill out your copyright notice in the Description page of Project Settings.


#include "UI_Manager/BattleUIManager.h"

/// <summary>
/// 初期化
/// </summary>
/// <param name="_BattleUI"></param>
void UBattleUIManager::Initialize(UBattleUI* _BattleUI)
{
	m_BattleWidget = _BattleUI;
}

/// <summary>
/// プレイヤーのHPUIに接続
/// </summary>
/// <param name="_CurrentHP"></param>
/// <param name="_MaxHP"></param>
void UBattleUIManager::UpdatePlayerHP(
	int32 _CurrentHP, int32 _MaxHP)
{
	if (!m_BattleWidget)
		return;

	m_BattleWidget->UpdatePlayerHP(_CurrentHP, _MaxHP);
}

/// <summary>
/// 敵のHPUIに接続
/// </summary>
/// <param name="_CurrentHP"></param>
/// <param name="_MaxHP"></param>
void UBattleUIManager::UpdateEnemyHP(
	int32 _CurrentHP, int32 _MaxHP)
{
	if (!m_BattleWidget)
		return;

	m_BattleWidget->UpdateEnemyHP(_CurrentHP, _MaxHP);
}

/// <summary>
/// サイコロの値UIに接続
/// </summary>
/// <param name="_DiceValue"></param>
void UBattleUIManager::UpdateDiceValue(int32 _DiceValue)
{
	if (!m_BattleWidget)
		return;

	m_BattleWidget->UpdateDiceValue(_DiceValue);
}

/// <summary>
/// コインの値UIに接続
/// </summary>
/// <param name="_CoinValue"></param>
void UBattleUIManager::UpdateCoinValue(int32 _CoinValue)
{
	if (!m_BattleWidget)
		return;

	m_BattleWidget->UpdateCoinValue(_CoinValue);
}

/// <summary>
/// /ターンUIに接続
/// </summary>
/// <param name="_TurnText"></param>
void UBattleUIManager::UpdateTurnText(const FText& _TurnText)
{
	if (!m_BattleWidget)
		return;

	m_BattleWidget->UpdateTurn(_TurnText);
}

/// <summary>
///	結果UIに接続
/// </summary>
/// <param name="_ResultText"></param>
void UBattleUIManager::UpdateBattleResult(const FText& _ResultText)
{
	if (!m_BattleWidget)
		return;

	m_BattleWidget->UpdateResult(_ResultText);
}

/// <summary>
/// 敵の行動UIに接続
/// </summary>
/// <param name="_EnemyAction"></param>
void UBattleUIManager::UpdateEnemyActionText(const FText& _EnemyAction)
{
	if (!m_BattleWidget)
		return;

	m_BattleWidget->UpdateEnemyAction(_EnemyAction);
}

/// <summary>
/// UIアクションボタン制御関数
/// </summary>
/// <param name="_IsEnabled"></param>
void UBattleUIManager::ControlActionButtonsEnabled(bool _IsEnabled)
{
	if (!m_BattleWidget)
		return;
	
	m_BattleWidget->ControlActionButtons(_IsEnabled);
}

/// <summary>
/// UIベットボタン制御関数
/// </summary>
/// <param name="_IsEnabled"></param>
void UBattleUIManager::ControlBetButtonsEnabled(bool _IsEnabled)
{
	if (!m_BattleWidget)
		return;

	m_BattleWidget->ControlBetlButtons(_IsEnabled);
}

/// <summary>
/// バトルUIを隠す
/// </summary>
void UBattleUIManager::HideBattleUI()
{
	if (m_BattleWidget)
		m_BattleWidget->SetVisibility(
			ESlateVisibility::Collapsed
		);
}

/// <summary>
/// バトルUIの表示、非表示を切り換える関数
/// </summary>
/// <param name="_Result"></param>
void UBattleUIManager::SetVisibility(EBattleResult _Result)
{
	if (!m_BattleWidget)
		return;

	if (_Result == EBattleResult::VICTORY ||
		_Result == EBattleResult::DEFEAT)
	{
		m_BattleWidget->SetVisibility(
			ESlateVisibility::Collapsed);

	}
	else
	{
		m_BattleWidget->SetVisibility(
			ESlateVisibility::Visible
		);
	}
}

/// <summary>
/// サイコロ演出停止関数
/// </summary>
void UBattleUIManager::StopDiceRoll()
{
	if (!m_BattleWidget)
		return;

	m_BattleWidget->StopDiceRoll();
}