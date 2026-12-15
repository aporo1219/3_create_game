// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Data/ItemData.h"
#include "ShopData.generated.h"

//ショップ情報
USTRUCT(BlueprintType)
struct FShopItemData
{
	GENERATED_BODY()

	//販売するアイテム
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category = "Shop")
	TObjectPtr<UItemData> m_ItemData;

	//販売価格
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category = "Shop",
		meta = (ClampMin = "0"))
	int32 m_Price{ 0 };
};

/**
 * 
 */
UCLASS(BlueprintType)
class GAMBLING_HERO_API UShopData : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
protected:
	//商品リスト
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category = "Shop")
	TArray<FShopItemData> m_ShopItemList;
	 
public:
	//商品リスト取得
	const TArray<FShopItemData>& GetShopItemList() const
	{
		return m_ShopItemList;
	}
};
