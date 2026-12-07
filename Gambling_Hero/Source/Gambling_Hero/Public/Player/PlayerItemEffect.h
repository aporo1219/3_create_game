// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/ItemData.h"
#include "PlayerItemEffect.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class GAMBLING_HERO_API UPlayerItemEffect : public UActorComponent
{
	GENERATED_BODY()

private:
	//プレイヤーの攻撃補正値
	int32 m_AttackBonus{ 0 };
	//プレイヤーの防御補正値
	int32 m_DefenseBonus{ 0 };

public:	
	// Sets default values for this component's properties
	UPlayerItemEffect();

   //アイテム効果の実行
	bool ExecuteItemEffect(UItemData* _Item);
	//攻撃力関数
	void ChangeAttackBonus(int32 _Amount);
	//防御力関数
	void ChangeDefenseBonus(int32 _Amount);
	//補正値のリセット
	void ResetItemBonus();
	//取得関数
	int32 GetAttackBonus() const { return m_AttackBonus; };
	int32 GetDefenseBonus() const { return m_DefenseBonus; };

};
