// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class ECameraType : uint8
{
NONE,//なし
MAP,//マップ
BATTLE,//バトル
TREASURE,//宝箱
SHOP,//店
REST//休憩所
};
