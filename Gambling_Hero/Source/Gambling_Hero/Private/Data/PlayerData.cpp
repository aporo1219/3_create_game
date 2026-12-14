// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/PlayerData.h"

/// <summary>
/// 初期化関数
/// </summary>
void UPlayerData::Initialize()
{
	m_CurrentHP = m_MaxHP;
	m_Coin = Constant::m_INIT_COIN;
}

/// <summary>
/// HP変更関数 
/// </summary>
/// <param name="_Value"></param>
void UPlayerData::ChangeHP(int32 _Value)
{
	m_CurrentHP = FMath::Clamp(
		m_CurrentHP + _Value,
		0,
		m_MaxHP
	);
}

/// <summary>
/// コイン変更関数
/// </summary>
/// <param name="_Value"></param>
void UPlayerData::ChangeCoin(int32 _Value)
{
	m_Coin = FMath::Max(0, m_Coin + _Value);
}