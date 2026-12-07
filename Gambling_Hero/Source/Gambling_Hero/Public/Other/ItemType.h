// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "ItemType.generated.h"

//アイテム効果の種類
UENUM(BlueprintType)
enum class EItemEffectType : uint8
{
	HEAL_HP,   //HP回復
	ATTACK_UP, //攻撃力上昇
	DEFENSE_UP,//防御力上昇
	GET_COIN   //コイン取得
};