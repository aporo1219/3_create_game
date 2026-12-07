// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/PlayerItemEffect.h"
#include "Actor/PlayerActor.h"

// Sets default values for this component's properties
UPlayerItemEffect::UPlayerItemEffect()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

/// <summary>
/// アイテムの効果実行関数
/// </summary>
/// <returns></returns>
bool UPlayerItemEffect::ExecuteItemEffect(UItemData* _Item)
{
	//アイテムがない場合
	if (!_Item)
		return false;

	//プレイヤーの取得
	APlayerActor* l_Player = Cast<APlayerActor>(GetOwner());

	if (!l_Player)
		return false;

	//アイテムの効果量
	int32 l_Value = _Item->GetItemValue();

	//アイテムの効果
	switch (_Item->GetItemType())
	{
		//HP回復
	case EItemEffectType::HEAL_HP:
		l_Player->HealHP(l_Value);
	    break;

		//攻撃アップ
	case EItemEffectType::ATTACK_UP:
		ChangeAttackBonus(l_Value);
		break;

		//防御アップ
	case EItemEffectType::DEFENSE_UP:
		ChangeDefenseBonus(l_Value);
		break;

		//コイン取得
	case EItemEffectType::GET_COIN:
		l_Player->ChangeMoney(l_Value);
		break;

	default:
		return false;
	}

	return true;
}

/// <summary>
/// 攻撃値の補正値変更関数
/// </summary>
/// <param name="_Amount"></param>
void UPlayerItemEffect::ChangeAttackBonus(int32 _Amount)
{
	m_AttackBonus += _Amount;
}

/// <summary>
///防御値の補正値変更関数
/// </summary>
/// <param name="_Amount"></param>
void UPlayerItemEffect::ChangeDefenseBonus(int32 _Amount)
{
	m_DefenseBonus += _Amount;
}

/// <summary>
/// 補正値のリセット関数
/// </summary>
void UPlayerItemEffect::ResetItemBonus()
{
	m_AttackBonus = 0;
	m_DefenseBonus = 0;
}
