// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Actor/EnemySpawer.h"
#include "Actor/PlayerSpawner.h"
#include "Manager/BattleCalcuManager.h"
#include "UI_Manager/BattleUIManager.h"
#include "Manager/PlayerActionManager.h"
#include "Manager/ResultManager.h"
#include "BattleManager.generated.h"

//戦闘状態
UENUM(BlueprintType)
enum class EBattleState : uint8
{
	NONE,
	PLAYER_TURN,
	ENEMY_TURN,
	VICTORY,
	DEFEAT
};

UCLASS()
class GAMBLING_HERO_API ABattleManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABattleManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	//現在の戦闘状態
	UPROPERTY(VisibleAnywhere, Category = "Battle")
	EBattleState m_BattleState = EBattleState::NONE;
	//戦闘中か
	bool m_IsBattle{ false };
	//ターン数
	int32 m_TurnCount{ 0 };
	//サイコロの値
	int32 m_DiceValue{ 0 };
	//敵取得
	UPROPERTY()
	TObjectPtr<AEnemyActor> m_Enemy;
	//生成した敵の配列
	TArray<TObjectPtr<AEnemyActor>> m_Enemies;
	//戦闘している敵の番号
	int32 m_CurrnetEnemyID{ 0 };
	//プレイヤーの取得
	UPROPERTY()
	TObjectPtr<APlayerActor> m_Player;
	//バトル中のUIを表示
	UPROPERTY()
	TObjectPtr<UBattleUIManager> m_BattleUIManager;
	//プレイヤーの行動
	UPROPERTY()
	EPlayerAction m_PlayerAction{ EPlayerAction::NONE };
	//防御値
	int32 m_Defense{ 0 };
	//プレイヤーアクションマネージャー
	UPROPERTY()
	TObjectPtr<UPlayerActionManager> m_PlayerActionManager;
	//ベット前の出目
	int32 m_PreviousDiceValue{ 0 };
	//ベット入力待ち
	bool m_IsWaitingBet{ false };
	//ResultManager
	UPROPERTY()
	TObjectPtr<AResultManager> m_ResultManager;
	//勝敗
	EBattleResult m_Result{ EBattleResult::NONE };
	//プレイヤーが移動中か
	bool m_IsPlayerMove{ false };
	//プレイヤーが元に戻っているか
	bool m_IsReturn{ false };
	//攻撃モーション終了
	bool m_IsWaitAttack{ false };

protected:
	//Spawner取得ポインター
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category = "Battle")
	TSubclassOf<AEnemySpawer> m_EnemySpawner;
	//プレイヤー取得ポインター
	UPROPERTY()
	TObjectPtr<APlayerSpawner> m_PlayerSpawner;

public:
	//取得関数
	EBattleState GetBattleState() const { return m_BattleState; };
	bool GetIsBattle() const { return m_IsBattle; };
	int32 GetTurnCount() const { return m_TurnCount; };
	APlayerActor* GetPlayer() const { return m_Player; };

	//プレイヤー初期化関数
	//戦闘開始
	void StartBattle(int32 _EnemyNum);
	//UIのボタンを受け付け、行動開始関数
	UFUNCTION(BlueprintCallable, Category = "Battle")
	void RequestPlayerAction(EPlayerAction _Action);
	//ベットボタンが押されたとき
	void RequestBet();
	//プレイヤーの移動後の処理
	void OnPlayerMoveCompleted();
	//プレイヤーの行動の確定
	void ConfirmedPlayerAction();
	//アイテム補正値リセット関数
	void ResetItemEffectBonus();
	//戦闘UIの表示更新関数
	void UpdateBattleUI();
	//UIマネージャー設定関数
	void SetBattleUIManager(UBattleUIManager* _UIManager);
	//プレイヤーターン終わり
	void EndPlayerTurn();
	//敵のターン開始
	void StartEnemyTurn();
	//敵の攻撃
	void AttackByEnemy();
	//勝利判定
	void JudeBattle();
	//勝利
	void Win();
	//敗北
	void Lose();
	//リザルトマネージャーに設定関数
	void SetResultManager(AResultManager* _ResultManager) { m_ResultManager = _ResultManager; };
	//リザルト表示関数
	void ShowResult(EBattleResult _Result);
};
