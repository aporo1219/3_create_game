// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Actor/PlayerActor.h"
#include "RestManager.generated.h"

class AGamePlayerController;
class ARestSpawner;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class GAMBLING_HERO_API URestManager : public UActorComponent
{
	GENERATED_BODY()

private:
	//コイン取得
	const int m_REWARD_COIN{ 20 };
	//HP回復
	const int m_REWARD_HP{ 20 };
	//プレイヤー
	UPROPERTY()
	TObjectPtr<APlayerActor> m_Player;
	//ゲームプレイコントローラー
	UPROPERTY()
	TObjectPtr<AGamePlayerController> m_PlayerController;
	//休憩所スポナー
	UPROPERTY()
	TObjectPtr<ARestSpawner> m_RestSpawner;
public:	
	// Sets default values for this component's properties
	URestManager();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	//休憩開始
	void StartRest(APlayerActor* _Player, 
		AGamePlayerController* _Controller,
		ARestSpawner* _Spawner);

	//報酬取得
	void GetReward();

	//休憩終了
	void EndRest();

	//プレイヤーチェック
	bool CheckPlayer();
};
