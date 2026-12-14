// Fill out your copyright notice in the Description page of Project Settings.


#include "Instance/MyGameInstance.h"

/// <summary>
/// 初期化
/// </summary>
void UMyGameInstance::Init()
{
	Super::Init();

	//プレイヤーデータ作成
	m_PlayerData = NewObject<UPlayerData>(this);

	if (m_PlayerData)
		//初期化
		m_PlayerData->Initialize();
}
