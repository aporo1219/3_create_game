// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ChestBox.generated.h"

class UItemData;

/**
 * 
 */
UCLASS()
class GAMBLING_HERO_API UChestBox : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
protected:
	//宝箱からでるアイテムList
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category = "Treasure")
	TArray<TObjectPtr<UItemData>> m_ItemsList;

public:
	//報酬アイテム取得関数 
	const TArray<TObjectPtr<UItemData>>& GetItemList() const
	{return m_ItemsList;};
};
