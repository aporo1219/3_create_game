// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/PlayerActor.h"
#include "Data/PlayerData.h"
#include "Instance/MyGameInstance.h"

// Sets default values
APlayerActor::APlayerActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//プレイヤーメッシュ生成
	m_PlayerMesh = CreateDefaultSubobject<
		USkeletalMeshComponent>(TEXT("PlayerMesh"));

	//RootComponentに設定
	RootComponent = m_PlayerMesh;

	//ダイスマネージャーのコンポーネントを作成
	m_DiceInventory =
		CreateDefaultSubobject<UDiseManager>(
			TEXT("DiceInventory")
		);
	//アイテムマネージャーのコンポーネントを作成
	m_ItemInventory =
		CreateDefaultSubobject<UItemManager>(
			TEXT("ItemInventory")
		);

	m_AnimationManager =
		CreateDefaultSubobject<UPlayerAnimationManager>(
			TEXT("AnimationManager")
		);

	m_AnimMoveManager =
		CreateDefaultSubobject<UPlayerAnimationMoveManager>(
			TEXT("AnimMoveManager")
		);

	m_ItemEffectManager =
		CreateDefaultSubobject<UPlayerItemEffect>(
			TEXT("PlayerItemEffect")
		);

}

// Called when the game starts or when spawned
void APlayerActor::BeginPlay()
{
	Super::BeginPlay();

	// GameInstanceを取得
	UMyGameInstance* l_GameInstance =
		Cast<UMyGameInstance>(
			GetGameInstance()
		);

	if (!l_GameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("No_GamblingGameInstance"));
		return;
	}

	m_PlayerData = l_GameInstance->GetPlayerData();

	if (!m_PlayerData)
	{
		UE_LOG(LogTemp, Error, TEXT("No_PlayerData"));
		return;
	}

	// Managerに設定
	m_ItemInventory->SetPlayerData(m_PlayerData);
	m_DiceInventory->SetPlayerData(m_PlayerData);

	// HP・コインを反映
	m_MaxHP = m_PlayerData->GetMaxHP();
	m_CurrentHP = m_PlayerData->GetCurrentHP();
	m_Money = m_PlayerData->GetCoin();

	// サイコロ処理
	DiceProcess();
	
}

// Called every frame
void APlayerActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

/// <summary>
/// ダメージ関数
/// </summary>
/// <param name="_Damage">ダメージ量</param>
void APlayerActor::ApplyDamage(int32 _Damage)
{
	//ダメージが0以下なら無効
	if (_Damage <= 0)
		return;

	m_PlayerData->ChangeHP(-_Damage);

	//HPを減らす(0になるまで)
	m_CurrentHP = m_PlayerData->GetCurrentHP();

	if (m_CurrentHP <= 0)
	{
		//アニメーション再生
		m_AnimationManager->PlayDeathAnim(m_PlayerMesh);
	}
}

/// <summary>
/// 体力の回復
/// </summary>
/// <param name="_Amount"></param>
void APlayerActor::HealHP(int32 _Amount)
{
	if (_Amount <= 0)
		return;

	m_PlayerData->ChangeHP(_Amount);

	m_CurrentHP = m_PlayerData->GetCurrentHP();
}

/// <summary>
/// お金の増減関数
/// </summary>
/// <param name="_Amount">量</param>
void APlayerActor::ChangeMoney(int32 _Amount)
{

	if (!m_PlayerData)
		return;

	//お金を増やす、減らす
	m_PlayerData->ChangeCoin(_Amount);

	m_Money = m_PlayerData->GetCoin();

	UE_LOG(
		LogTemp,
		Warning,
		TEXT("Player_Money: %d"),
		m_Money
	);
}

/// <summary>
/// サイコロの処理
/// </summary>
/// <returns></returns>
int32 APlayerActor::DiceProcess()
{
	//使用サイコロを取得
	UDiceData* l_Dice = m_DiceInventory->GetUsingDice();
    
	//サイコロが設定されてない場合
	if (!l_Dice)
	{
		UE_LOG(LogTemp, Warning, TEXT("No_Dice"));
		return 0;
	}

	//選択しているサイコロの全マスを取得
	const TArray<int32>& l_DiceValues = l_Dice->GetDiceValue();

	//出目が設定されてない場合
	if (l_DiceValues.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("No_DiceValue"));
		return 0;
	}

	//出目の抽選
	int32 l_RandomIndex =
		FMath::RandRange(0, l_DiceValues.Num() - Constant::m_RADOM);

	//結果
	int32 l_Result = l_DiceValues[l_RandomIndex];


	UE_LOG(
		LogTemp,
		Warning,
		TEXT("Dice_Value : % d"),
		l_Result
	);

	return l_Result;
}

/// <summary>
/// アイテムの使用可否
/// </summary>
/// <param name="_Item"></param>
/// <returns></returns>
bool APlayerActor::UseItem(UItemData* _Item)
{
	if (!_Item || !m_ItemInventory || !m_ItemEffectManager)
		return false;

	if (m_ItemInventory->GetItemNum(_Item) <= 0)
		return false;

	// アイテムを消費
	if (!m_ItemInventory->UsingItem(_Item))
		return false;

	// アイテム効果を実行
	if (!m_ItemEffectManager->ExecuteItemEffect(_Item))
	{
		// 効果実行に失敗した場合は所持数を戻す
		m_ItemInventory->AddItem(_Item);
		return false;
	}

	return true;
}

/// <summary>
/// お金の支払い
/// </summary>
/// <param name="_Amount">支払い量</param>
/// <returns>可否</returns>
bool APlayerActor::PayMoney(int32 _Amount)
{
	if (_Amount <= 0 || !m_PlayerData)
		return false;

	if (m_PlayerData->GetCoin() < _Amount)
		return false;

	m_PlayerData->ChangeCoin(-_Amount);

	m_Money = m_PlayerData->GetCoin();

	return true;
}