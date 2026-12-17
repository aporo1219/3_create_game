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
	//Barの初期化
	static constexpr float m_NORMARIZE_BAR{ 1.0f };
	//ランダム用定数
	static constexpr int32 m_RADOM{ 1 };
	//サイコロ加算定数
	static constexpr int32 m_SUCCES_BET{ 2 };
	//サイコロ最小
	static constexpr int32 m_MIN_DICE{ 1 };
	//サイコ最大
	static constexpr int32 m_MAX_DICE{ 6 };
	//最初のコイン数
	static constexpr int32 m_INIT_COIN{ 100 };
	//ベット額
	static constexpr int32 m_Bet_Value{ 10 };
	//UIのpri
	static constexpr int32 m_UI_PRI{ 20 };
	//マップの中間層の最小数
	static constexpr int32 m_MIN_MASS{ 2 };
	//マップの中間層の最大数
	static constexpr int32 m_MAX_MASS{ 4 };
	//マスの生成位置のX座標
	static constexpr float m_CREATE_MASS_POS_X{ 200.0f };
	//マスの生成位置のY座標
	static constexpr float m_CREATE_MASS_POS_Y{ 150.0f };
	//生成位置補正値
	static constexpr float m_CORRECTION_POS{ 0.5f };
	//生成数補正値
	static constexpr int m_CORRECTION_NUM{ 1 };
	//敵の生成数最小
	static constexpr int m_CREATE_ENEMY_MIN{ 1 };
	//敵の生成数最大
	static constexpr int m_CREATE_ENEMY_MAX{ 3 };
	//敵の生成の間隔値
	static constexpr float m_SPACE_POS{ 200.0f };
	//カメラの切り換えスピード
	static constexpr float m_CHANGE_CAMERA_SPEED{ 0.5f };
	//プレイヤーの攻撃移動モーション
	static constexpr float m_PLAYER_ALPHA_TIME{ 1.0f };
	//敵との距離
	static constexpr float m_ATTACK_SPOT{ 150.0f };
	//アニメーションストップポイント
	static constexpr float m_ANIM_STOP_POINT{ 0.2f };
};
