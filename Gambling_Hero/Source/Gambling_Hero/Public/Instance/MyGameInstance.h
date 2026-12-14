// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Data/PlayerData.h"
#include "MyGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class GAMBLING_HERO_API UMyGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
protected:
	//プレイヤーデータ
	UPROPERTY()
	TObjectPtr<UPlayerData> m_PlayerData;
public:
	//初期化
	virtual void Init() override;

    //プレイヤーデータ取得
    UPlayerData* GetPlayerData() const
	{
		return m_PlayerData;
	}
};
