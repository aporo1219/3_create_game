// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MassType.generated.h"

 //ƒ}ƒX‚ÌŽí—Þ
UENUM(BlueprintType)
enum class EMapMassType : uint8
{
	NONE,
	START,
	BATTLE,
	TREASURE,
	SHOP,
	REST,
	BOSS
};