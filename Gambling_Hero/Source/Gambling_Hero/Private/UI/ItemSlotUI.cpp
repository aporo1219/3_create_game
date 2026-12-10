// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/ItemSlotUI.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Data/ItemData.h"
#include "Actor/PlayerActor.h"
#include "Player/PlayerItemEffect.h"

/// <summary>
/// Widget生成
/// </summary>
void UItemSlotUI::NativeConstruct()
{
	Super::NativeConstruct();

	if (m_ItemButton)
		m_ItemButton->OnClicked.AddDynamic(
			this,
			&UItemSlotUI::OnItemButtonClicked);
}

/// <summary>
/// アイテム枠の初期化
/// </summary>
/// <param name="_Item"></param>
/// <param name="_ItemNum"></param>
/// <param name="_Player"></param>
void UItemSlotUI::InitItem(UItemData* _Item, int32 _ItemNum, APlayerActor* _Player)
{
	if (!_Item || !_Player)
		return;

	m_ItemData = _Item;
	m_Player = _Player;

	if (m_ItemNameText)
		m_ItemNameText->SetText(_Item->GetItemName());

	if (m_ItemNumText)
		m_ItemNumText->SetText(
			FText::FromString(
				FString::Printf(TEXT("x%d"), _ItemNum)
			)
		);
}

/// <summary>
/// アイテム使用処理
/// </summary>
void UItemSlotUI::OnItemButtonClicked()
{
	if (!m_ItemData || !m_Player)
		return;

	//アイテム使用
	if (!m_Player->UseItem(m_ItemData))
		return;
	
	//アイテムの個数を取得
	int32 l_ItemNum =
		m_Player->GetItemInventory()->GetItemNum(m_ItemData);

	if (l_ItemNum > 0)
	{
		if (m_ItemNumText)
		{
			m_ItemNumText->SetText(
				FText::FromString(
					FString::Printf(TEXT("%d"), l_ItemNum)
				)
			);
		}
	}
}