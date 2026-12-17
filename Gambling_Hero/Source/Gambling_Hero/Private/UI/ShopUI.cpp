// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/ShopUI.h"
#include "UI/ShopItemUI.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/HorizontalBox.h"
#include "Controller/GamePlayerController.h"
#include "Actor/PlayerActor.h"
#include "TimerManager.h"

void UShopUI::NativeConstruct()
{
    Super::NativeConstruct();

    HideMessage();

    if (m_CloseButton)
    {
        m_CloseButton->OnClicked.AddUniqueDynamic(
            this,
            &UShopUI::OnCloseButtonClicked
        );
    }
}

/// <summary>
/// 初期化関数
/// </summary>
/// <param name="_ShopData"></param>
/// <param name="_Player"></param>
void UShopUI::InitShop(
    UShopData* _ShopData,
    APlayerActor* _Player)
{
    m_ShopData = _ShopData;
    m_Player = _Player;

    UpdateShop();
}

/// <summary>
/// ショップ更新関数
/// </summary>
void UShopUI::UpdateShop()
{
    if (!m_ShopData || !m_Player || !m_ItemListBox)
        return;

    // 商品一覧をクリア
    m_ItemListBox->ClearChildren();

    const TArray<FShopItemData>& l_ItemList =
        m_ShopData->GetShopItemList();

    // 商品を登録順に表示
    for (const FShopItemData& l_Item : l_ItemList)
    {
        if (!l_Item.m_ItemData || !m_ShopItemWidgetClass)
            continue;

        UShopItemUI* l_ItemWidget =
            CreateWidget<UShopItemUI>(
                GetWorld(),
                m_ShopItemWidgetClass
            );

        if (!l_ItemWidget)
            continue;

        //ショップアイテムの初期化
        l_ItemWidget->Init(
            l_Item.m_ItemData,
            l_Item.m_Price,
            this
        );

        //横並びに表示
        m_ItemListBox->AddChildToHorizontalBox(l_ItemWidget);
    }

    // 所持コイン表示
    if (m_CoinText)
    {
        m_CoinText->SetText(
            FText::AsNumber(m_Player->GetMoney())
        );
    }
}

/// <summary>
/// ショップUIを閉じる関数
/// </summary>
void UShopUI::OnCloseButtonClicked()
{
    if (m_PlayerController)
    {
        m_PlayerController->CloseShopUI();
    }
}

/// <summary>
/// 商品購入関数
/// </summary>
/// <param name="_ItemData"></param>
/// <param name="_Price"></param>
void UShopUI::BuyItem(UItemData* _ItemData, int32 _Price)
{
    if (!m_Player || !_ItemData)
        return;


    //アイテム管理クラス取得
    UItemManager* l_ItemManager =
        m_Player->GetItemInventory();

    if (!l_ItemManager)
        return;

    // 所持コイン確認
    if (m_Player->GetMoney() < _Price)
    {
        ShowMessage(
            FText::FromString(TEXT("Shortage of Coins!"))
        );

        return;
    }

    //コイン消費
    if (!m_Player->PayMoney(_Price))
        return;

    //アイテム追加
    l_ItemManager->AddItem(_ItemData, m_BUY_ITEM);

    //ショップ更新
    UpdateShop();
}

/// <summary>
///　プレイヤーコントローラーセット関数
/// </summary>
/// <param name="_Controller"></param>
void UShopUI::SetPlayerController(AGamePlayerController* _Controller)
{
    m_PlayerController = _Controller;
}

/// <summary>
///お金がない場合メッセージを表示する
/// </summary>
/// <param name="_Message"></param>
void UShopUI::ShowMessage(const FText& _Message)
{
    if (!m_MessageText)
        return;

    //メッセージ表示
    m_MessageText->SetText(_Message);
    m_MessageText->SetVisibility(ESlateVisibility::Visible);

    //既存タイマーを削除
    GetWorld()->GetTimerManager().ClearTimer(
        m_MessageTimerHandle
    );

    //2秒後に非表示
    GetWorld()->GetTimerManager().SetTimer(
        m_MessageTimerHandle,
        this,
        &UShopUI::HideMessage,
        m_HIDE_MESSAGE_TIME,
        false
    );
}


/// <summary>
/// メッセージを隠す
/// </summary>
void UShopUI::HideMessage()
{
    if (!m_MessageText)
        return;

    m_MessageText->SetVisibility(
        ESlateVisibility::Collapsed
    );
}