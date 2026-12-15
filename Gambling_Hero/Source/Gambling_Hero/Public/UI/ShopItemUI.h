// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ShopItemUI.generated.h"

class UTextBlock;
class UButton;
class UItemData;
class UShopUI;

/**
 * 
 */
UCLASS()
class GAMBLING_HERO_API UShopItemUI : public UUserWidget
{
	GENERATED_BODY()
	
protected:
    // アイテム名
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> m_ItemNameText;

    // アイテム説明
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> m_ItemDescriptionText;

    // 価格
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> m_PriceText;

    // 購入ボタン
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> m_BuyButton;

    // アイテムデータ
    UPROPERTY()
    TObjectPtr<UItemData> m_ItemData;

    // 親ショップUI
    UPROPERTY()
    TObjectPtr<UShopUI> m_ShopUI;

    // 販売価格
    int32 m_Price{0};

protected:
    virtual void NativeConstruct() override;

    UFUNCTION()
    void OnBuyButtonClicked();

public:
    //初期化
    void Init(UItemData* _ItemData, 
        int32 _Price, UShopUI* _ShopUI);

    //商品表示
    void ShowItem();
};
