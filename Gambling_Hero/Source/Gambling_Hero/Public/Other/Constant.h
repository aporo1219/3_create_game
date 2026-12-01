// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */
class GAMBLING_HERO_API Constant
{
public:
	Constant();
	~Constant();

public:
	//ランダム用定数
	static constexpr int32 m_RADOM{ 1 };
	//サイコロ加算定数
	static constexpr int32 m_SUCCES_BET{ 2 };
	//ベット額
	static constexpr int32 m_Bet_Value{ 10 };
	//UIのpri
	static constexpr int32 m_UI_PRI{ 20 };
	//カメラの切り換えスピード
	static constexpr float m_CHANGE_CAMERA_SPEED{ 0.5f };
	//プレイヤーの攻撃移動モーション
	static constexpr float m_PLAYER_ALPHA_TIME{ 1.0f };
	//敵との距離
	static constexpr float m_ATTACK_SPOT{ 150.0f };
	//アニメーションストップポイント
	static constexpr float m_ANIM_STOP_POINT{ 0.2f };
};
