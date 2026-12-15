// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/ChestUI.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Data/ChestBox.h"
#include "Data/ItemData.h"
#include "Actor/PlayerActor.h"
#include "Manager/ItemManager.h"
#include "Controller/GamePlayerController.h"

void UChestUI::NativeConstruct()
{
    Super::NativeConstruct();

    if (m_OpenButton)
    {
        m_OpenButton->OnClicked.AddDynamic(
            this, &UChestUI::OnOpenButtonClicked);
    }

    if (m_CloseButton)
    {
        m_CloseButton->OnClicked.AddDynamic(
            this, &UChestUI::OnCloseButtonClicked);
    }

    if (m_RewardNameText)
        m_RewardNameText->SetText(FText::GetEmpty());

    if (m_RewardDescriptionText)
        m_RewardDescriptionText->SetText(FText::GetEmpty());
}

/// <summary>
/// 開けるボタンの処理関数
/// </summary>
void UChestUI::OnOpenButtonClicked()
{
    if (!m_ChestData || !m_Player)
        return;

    //アイテムの取得
    const TArray<TObjectPtr<UItemData>>& l_ItemList =
        m_ChestData->GetItemList();

    if (l_ItemList.Num() <= 0)
        return;

    //ランダムに選択
    int32 l_RandomIndex =
        FMath::RandRange(0, l_ItemList.Num() - Constant::m_RADOM);

    UItemData* l_RewardItem = l_ItemList[l_RandomIndex];

    if (!l_RewardItem)
        return;

    //アイテム管理
    UItemManager* l_ItemManager =
        m_Player->GetItemInventory();

    if (!l_ItemManager)
        return;

    //アイテム追加
    l_ItemManager->AddItem(l_RewardItem, m_ITEM_NUM);

    //報酬表示
    ShowReward(
        l_RewardItem->GetItemName(),
        l_RewardItem->GetItemDescription()
    );

    //二重取得防止
    m_OpenButton->SetIsEnabled(false);
}

/// <summary>
/// 閉じるボタンの処理関数
/// </summary>
void UChestUI::OnCloseButtonClicked()
{
    if (m_PlayerController)
       m_PlayerController->CloseChestUI();

    SetVisibility(ESlateVisibility::Collapsed);
}

/// <summary>
/// 初期化関数
/// </summary>
/// <param name="_Data"></param>
/// <param name="_Player"></param>
void UChestUI::InitChest(UChestBox* _Data, APlayerActor* _Player)
{
    if (!_Data || !_Player)
        return;

    m_ChestData = _Data;
    m_Player = _Player;
}

/// <summary>
/// 報酬表示関数
/// </summary>
/// <param name="_Name"></param>
/// <param name="_Description"></param>
void UChestUI::ShowReward(
    const FText& _Name,
    const FText& _Description
)
{
    if (m_RewardNameText)
        m_RewardNameText->SetText(_Name);

    if (m_RewardDescriptionText)
        m_RewardDescriptionText->SetText(_Description);
}

/// <summary>
/// ゲームプレイヤーコントローラセット関数
/// </summary>
/// <param name="_Controller"></param>
void UChestUI::SetPlayerController(
    AGamePlayerController* _Controller
)
{
    m_PlayerController = _Controller;
}