// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/ShopItemUI.h"
#include "UI/ShopUI.h"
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
	m_ItemData = _ItemData;
	m_Price = _Price;
	m_ShopUI = _ShopUI;

	ShowItem();
}

/// <summary>
/// 商品表示
/// </summary>
void UShopItemUI::ShowItem()
{
	if (!m_ItemData)
		return;

	//アイテムの名前をテキストにセット
	if (m_ItemNameText)
		m_ItemNameText->SetText(m_ItemData->GetItemName());

	//アイテムの説明をテキストにセット
	if (m_ItemDescriptionText)
		m_ItemDescriptionText->SetText(
			m_ItemData->GetItemDescription()
		);

	//アイテムの価格をテキストにセット
	if (m_PriceText)
		m_PriceText->SetText(
			FText::AsNumber(m_Price)
		);
}

/// <summary>
/// ボタンが押された時の処理
/// </summary>
void UShopItemUI::OnBuyButtonClicked()
{
	if (!m_ShopUI || !m_ItemData)
		return;

	//購入処理
	m_ShopUI->BuyItem(m_ItemData, m_Price);
}