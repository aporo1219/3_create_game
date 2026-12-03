// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Data/MapMassData.h"
#include "Other/Constant.h"
#include "Other/MassType.h"
#include "MapData.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class GAMBLING_HERO_API UMapData : public UPrimaryDataAsset
{
	GENERATED_BODY()


protected:
	//マップ内の全マスデータ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Map")
	TArray<TObjectPtr<UMapMassData>> m_MapMasses;
private:
	//中間層に置くマスの種類
	TArray<EMapMassType> m_MassTypes =
	{
		EMapMassType::BATTLE,
		EMapMassType::TREASURE,
		EMapMassType::SHOP,
		EMapMassType::REST
	};

public:
	//マスの追加
	UMapMassData* AddMapMass();
	//マスの初期化
	void InitMass();
	//マスをつなげる
	void ConnectMass(TArray<TArray<int32>> _Floors,
		UMapMassData* _Start,
		UMapMassData* _BossMass);
	//マス取得関数
	UMapMassData* GetMapMass(int32 _ID)const;
	//全マス取得関数
	const TArray<TObjectPtr<UMapMassData>>& GetMapMasses()const
	{
		return m_MapMasses;
	};
};
