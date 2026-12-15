// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/ShopItemUI.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Data/ItemData.h"

void UShopItemUI::NativeConstruct()
{
	Super::NativeConstruct();

	if (m_BuyButton)
		m_BuyButton->OnClicked.AddUniqueDynamic(
			this,
			&UShopItemUI::OnBuyButtonClicked
		);
}

/// <summary>
/// 初期化
/// </summary>
/// <param name="_ItemData"></param>
/// <param name="_Price"></param>
/// <param name="_ShopUI"></param>
void UShopItemUI::Init(UItemData* _ItemData,
	int32 _Price, UShopUI* _ShopUI)
{

}

/// <summary>
/// 商品表示
/// </summary>
void UShopItemUI::ShowItem()
{

}

/// <summary>
/// ボタンが押された時の処理
/// </summary>
void UShopItemUI::OnBuyButtonClicked()
{

}