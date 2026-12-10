// Fill out your copyright notice in the Description page of Project Settings.


#include "Manager/BattleManager.h"
#include "Manager/BattleCalcuManager.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ABattleManager::ABattleManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ABattleManager::BeginPlay()
{
	Super::BeginPlay();

	//スポナーがあるかチェック
	if (!m_EnemySpawner)
		return;

	
	m_PlayerSpawner = Cast<APlayerSpawner>(
		UGameplayStatics::GetActorOfClass(
			GetWorld(),
			APlayerSpawner::StaticClass())
	);


	//プレイヤーのスポーンを取得出来たか
	if (!m_PlayerSpawner)
		return;

	//プレイヤーアクションマネージャーの生成
	m_PlayerActionManager =
		NewObject<UPlayerActionManager>(this);

	if (!m_PlayerActionManager)
		return;
}

// Called every frame
void ABattleManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!m_Player)
		return;

	//攻撃アニメーション終了待ち
	if (m_IsWaitAttack)
	{
		if (m_Player->GetAnimationManager()->GetIsPlayingAttack())
			return;

		//攻撃終了
		m_IsWaitAttack = false;

		//帰還開始
		m_IsReturn = true;
		m_IsPlayerMove = true;

		//m_Player->GetMovementAnimManager()->ReturnStartLoc();

		return;
	}

	//移動中でなければ終了
	if (!m_IsPlayerMove)
		return;

	//まだ移動中なら待機
	/*if (m_Player->GetMovementAnimManager()->GetIsMove())
		return;*/

	//移動完了
	m_IsPlayerMove = false;

	//帰還完了
	if (m_IsReturn)
	{
		m_IsReturn = false;

		EndPlayerTurn();
		return;
	}

	//敵への接近完了
	OnPlayerMoveCompleted();
}

/// <summary>
/// バトルUIマネージャーの設定関数
/// </summary>
/// <param name="_UIManager"></param>
void ABattleManager::SetBattleUIManager(
	UBattleUIManager* _UIManager)
{
	m_BattleUIManager = _UIManager;
}

/// <summary>
/// バトルUIの更新関数
/// </summary>
void ABattleManager::UpdateBattleUI()
{
	if (!m_BattleUIManager || !m_Player || !m_Enemy)
		return;

	//プレイヤーのHP
	m_BattleUIManager->UpdatePlayerHP(
		m_Player->GetCurrentHP(), m_Player->GetMaxHP());

	//敵のHP
	m_BattleUIManager->UpdateEnemyHP(
		m_Enemy->GetCurrentHP(), m_Enemy->GetMaxHP());

	//サイコロの値
	m_BattleUIManager->UpdateDiceValue(m_DiceValue);

	//お金
	m_BattleUIManager->UpdateCoinValue(m_Player->GetMoney());

}
/// <summary>
/// 戦闘開始
/// </summary>
void ABattleManager::StartBattle(int32 _EnemyNum)
{
	//戦闘時だったら飛ばす
	if (m_IsBattle)
		return;

	
	m_IsBattle = true;
	m_TurnCount++;
	m_BattleState = EBattleState::PLAYER_TURN;

	//敵の生成位置
	FVector l_EnemySpawnLoc = FVector(700.0f, 300.0f, 000.0f);

	//スポナー生成
	AEnemySpawer* l_SpawnerE =
		Cast<AEnemySpawer>(
			UGameplayStatics::GetActorOfClass(
				GetWorld(),
				AEnemySpawer::StaticClass()
			)
		);

	//スポナーが生成されたか
	if (!l_SpawnerE)
		return;

	//敵を指定数生成
	m_Enemies = l_SpawnerE->SpawnEnemies(_EnemyNum);

	//生成されたか
	if (m_Enemies.Num() == 0)
		return;

	//最初の敵の取得
	m_CurrnetEnemyID = 0;
	m_Enemy = m_Enemies[m_CurrnetEnemyID];

	if (!m_Enemy)
		return;

	//プレイヤーの生成
	if (m_PlayerSpawner)
		m_Player = m_PlayerSpawner->Spawn();

	//アイテム使用時の効果リセット
	ResetItemEffectBonus();

	//アイテムインベントリ初期化
	if (m_BattleUIManager)
		m_BattleUIManager->InitItemInventory(m_Player);

	UpdateBattleUI();


	if (m_BattleUIManager)
		m_BattleUIManager->StopDiceRoll();

	if (m_BattleUIManager)
	{
		m_BattleUIManager->UpdateTurnText(
			FText::FromString(TEXT("Player_Turn")));
	}

	if (m_BattleUIManager)
	{
		m_BattleUIManager->ControlActionButtonsEnabled(true);
		m_BattleUIManager->ControlBetButtonsEnabled(false);
	}
}

/// <summary>
/// UIのボタン受け付け、処理に移行する関数
/// </summary>
void ABattleManager::RequestPlayerAction(EPlayerAction _Action)
{
	//戦闘中じゃない場合,	プレイヤー、敵がいるか,プレイヤーのターンじゃない場合
	if (!m_IsBattle || m_BattleState != EBattleState::PLAYER_TURN
		|| !m_Player || !m_Enemy)
		return;

	//ベット待ち中は別の行動を受け付けない
	if (m_IsWaitingBet)
		return;

	//行動の保存
	m_PlayerAction = _Action;

   //行動の実行
	m_DiceValue = m_PlayerActionManager->ExecuteAction(
		m_PlayerAction,
		m_Player,
		m_Enemy
	);

	//攻撃の場合
	if (m_PlayerAction == EPlayerAction::ATTACK)
	{
		//最初の出目を保存
		m_PreviousDiceValue = m_DiceValue;

		//ベット入力待ち
		m_IsWaitingBet = true;

		//UI更新
		UpdateBattleUI();

		if (m_BattleUIManager)
		{
			m_BattleUIManager->ControlActionButtonsEnabled(false);
			m_BattleUIManager->ControlBetButtonsEnabled(true);
		}

		return;
	}

	//防御値の保存
	if (m_PlayerAction == EPlayerAction::DEFENSE)
	{
		UpdateBattleUI();

		//防御の確定
		ConfirmedPlayerAction();
		return;
	}

	//UI更新
	UpdateBattleUI();

	//勝敗判定
	JudeBattle();

	if (!m_IsBattle)
		return;

	//敵のターン
	EndPlayerTurn();
}


/// <summary>
/// ベット受付処理関数
/// </summary>
void ABattleManager::RequestBet()
{
	UE_LOG(LogTemp, Warning, TEXT("RequestBet Called"));

	//ベット待ちじゃなければ受付しない
	if (!m_IsBattle || m_BattleState != EBattleState::PLAYER_TURN
		|| !m_Player || !m_Enemy || !m_IsWaitingBet ||
		m_PlayerAction != EPlayerAction::ATTACK)
		return;

	//コインを払えるか
	if (!m_Player->CanBet())
	{
		UE_LOG(LogTemp, Warning, TEXT("Not enough money to bet"));
		return;
	}

	//コインの支払い
	if (!m_Player->PayMoney(Constant::m_Bet_Value))
	{
		UE_LOG(LogTemp, Warning, TEXT("Not Money"));
		return;
	}
	//2回目降る
	int32 l_NewDiceValue = m_Player->DiceProcess();
	//2回目の出目から最終攻撃値を計算
	m_DiceValue = BattleCalcuManager::CalcuDice(
		m_PreviousDiceValue, l_NewDiceValue, true);
	//UI更新
	UpdateBattleUI();
   //敵のターンへ
	ConfirmedPlayerAction();
}

/// <summary>
/// プレイヤーの行動確定関数
/// </summary>
void ABattleManager::ConfirmedPlayerAction()
{
	UE_LOG(LogTemp, Warning, TEXT("ConfirmedPlayerAction Called"));

	if (!m_IsBattle || m_BattleState != EBattleState::PLAYER_TURN
		|| !m_Player || !m_Enemy || !m_PlayerActionManager)
		return;

	//ベット待ちを解除
	m_IsWaitingBet = false;

	if (m_BattleUIManager)
	{
		m_BattleUIManager->ControlActionButtonsEnabled(false);
		m_BattleUIManager->ControlBetButtonsEnabled(false);
	}

	// アイテム効果マネージャー
	UPlayerItemEffect* l_ItemEffect =
		m_Player->GetItemEffectManager();

	//攻撃値の計算
	if (m_PlayerAction == EPlayerAction::ATTACK)
	{
		m_IsPlayerMove = true;

		//敵の位置に移動
		/*m_Player->GetMovementAnimManager()->StartMove(
			m_Enemy->GetActorLocation());*/

		return;
	}

	//ガード
	else if (m_PlayerAction == EPlayerAction::DEFENSE)
	{
		// サイコロの最終値に攻撃補正を加算
		if (l_ItemEffect)
		{
			m_DiceValue += l_ItemEffect->GetAttackBonus();
		}

		//サイコロの値に防御補正加算
		m_Defense = m_DiceValue;

		if (l_ItemEffect)
			m_Defense += l_ItemEffect->GetDefenseBonus();

		//アニメーション再生
		m_Player->GetAnimationManager()->PlayDefenceAnim(
			m_Player->GetPlayerMesh()
		);
		return;
	}
}

/// <summary>
/// アイテム使用時の効果をリセット
/// </summary>
void ABattleManager::ResetItemEffectBonus()
{
	if (!m_Player || !m_Player->GetItemEffectManager())
		return;

	m_Player->GetItemEffectManager()->ResetItemBonus();
}
/// <summary>
/// プレイヤーの攻撃終了後の処理関数
/// </summary>
void ABattleManager::OnPlayerMoveCompleted()
{
	//攻撃アニメーション再生
	if (m_Player)
	{
		m_Player->GetAnimationManager()->PlayAttackAnim(
			m_Player->GetPlayerMesh()
		);
	}
	m_PlayerActionManager->ApplyAttackDamage(m_DiceValue, m_Enemy);

	//UI更新
	UpdateBattleUI();

	//勝敗判定
	JudeBattle();


	//戦闘終了
	if (!m_IsBattle)
		return;

	//攻撃アニメーション終了待ち
	m_IsWaitAttack = true;
}


/// <summary>
/// プレイヤーターン終わり
/// </summary>
void ABattleManager::EndPlayerTurn()
{
	if (!m_IsBattle ||
		m_BattleState != EBattleState::PLAYER_TURN)
		return;

	StartEnemyTurn();
}

/// <summary>
/// 敵のターンスタート
/// </summary>
void ABattleManager::StartEnemyTurn()
{
	m_BattleState = EBattleState::ENEMY_TURN;

	if (m_BattleUIManager)
	{
		m_BattleUIManager->UpdateTurnText(
			FText::FromString(TEXT("EnemyTurn"))
		);
	}

	AttackByEnemy();

	if (!m_IsBattle)
		return;

	if (m_Player->GetCurrentHP() <= 0)
	{
		Lose();
		return;
	}

	m_TurnCount++;
	m_BattleState = EBattleState::PLAYER_TURN;

	if (m_BattleUIManager)
	{
		m_BattleUIManager->UpdateTurnText(
			FText::FromString(TEXT("PlayerTurn"))
		);

		m_BattleUIManager->ControlActionButtonsEnabled(true);
		m_BattleUIManager->ControlBetButtonsEnabled(false);
	}
}

/// <summary>
/// 敵の攻撃
/// </summary>
void ABattleManager::AttackByEnemy()
{
	int32 l_Defense = 0;
	bool l_IsPlayerGuard = false;

	//プレイヤーが防御選択時
	if (m_PlayerAction == EPlayerAction::DEFENSE)
	{
		l_Defense = m_Defense;
		l_IsPlayerGuard = true;
	}

	//敵の行動を保存
	for (AEnemyActor* l_Enemy : m_Enemies)
	{
		//敵が存在しない場合
		if (!l_Enemy)
			continue;

		//HP0の敵は行動しない
		if (l_Enemy->GetCurrentHP() <= 0)
			continue;

		//プレイヤー生存チェック
		if (m_Player->GetCurrentHP() <= 0)
			break;

		UEnemyActionData* l_Action = l_Enemy->SelectAction();

		if (!l_Action)
			continue;

		// 敵が選択した行動を表示
		if (m_BattleUIManager)
		{
			m_BattleUIManager->UpdateEnemyActionText(
				FText::Format(
					FText::FromString(TEXT("EnemyAction:{0}")),
					l_Action->GetActionName()
				)
			);
		}

		//敵の行動
		l_Enemy->ExecuteAction(
			l_Action,
			m_Player,
			m_Defense,
			l_IsPlayerGuard
		);

		//UI更新
		UpdateBattleUI();

		//勝敗判定判定
		JudeBattle();
	}

	//防御のリセット
	m_Defense = 0;
	m_PlayerAction = EPlayerAction::NONE;

	//UI更新
	UpdateBattleUI();

	if (m_BattleUIManager)
		m_BattleUIManager->StopDiceRoll();
}	

/// <summary>
/// 戦闘の勝敗
/// </summary>
void ABattleManager::JudeBattle()
{
	if (!m_Enemy || !m_Player || !m_IsBattle)
		return;

	if (m_Enemy->GetCurrentHP() <= 0)
	{
		//次の敵がいるかのチェック
		m_CurrnetEnemyID++;

		if (m_CurrnetEnemyID < m_Enemies.Num())
		{
			//次の敵に切り替え
			m_Enemy = m_Enemies[m_CurrnetEnemyID];

			UpdateBattleUI();
			return;
		}
		//プレイヤーの勝ち
		Win();
		return;
	}
	else if (m_Player->GetCurrentHP() <= 0)
	{
		//敵の勝ち
		Lose();
		return;
	}
}

/// <summary>
/// 勝利関数
/// </summary>
void ABattleManager::Win()
{
	m_IsBattle = false;
	//アイテム使用時の効果リセット
	ResetItemEffectBonus();
	m_BattleState = EBattleState::VICTORY;
	m_Result = EBattleResult::VICTORY;
	m_BattleUIManager->SetVisibility(m_Result);
	ShowResult(m_Result);

}

/// <summary>
/// 敗北関数
/// </summary>
void ABattleManager::Lose()
{
	m_IsBattle = false;
	//アイテム使用時の効果リセット
	ResetItemEffectBonus();
	m_BattleState = EBattleState::DEFEAT;
	m_Result = EBattleResult::DEFEAT;
	m_BattleUIManager->SetVisibility(m_Result);
	ShowResult(m_Result);
}

/// <summary>
/// リザルト画面表示関数
/// </summary>
/// <param name="_Result"></param>
void ABattleManager::ShowResult(EBattleResult _Result)
{
	if (m_ResultManager)
		m_ResultManager->ShowResult(_Result);
}

/// <summary>
/// アイテムインベントリ初期化
/// </summary>
/// <param name="_Player"></param>
void UBattleUIManager::InitItemInventory(APlayerActor* _Player)
{
	if (!m_BattleWidget || !_Player)
		return;

	m_BattleWidget->InitItemInventory(_Player);
}

/// <summary>
/// アイテムインベントリ更新
/// </summary>
void UBattleUIManager::UpdateItemInventory()
{
	if (!m_BattleWidget)
		return;

	m_BattleWidget->UpdateItemInventory();
}