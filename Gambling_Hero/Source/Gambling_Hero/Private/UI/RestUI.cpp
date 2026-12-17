// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/RestUI.h"
#include "Manager/RestManager.h"
#include "Components/Button.h"

/// <summary>
/// 初期化処理
/// </summary>
void URestUI::NativeConstruct()
{
    Super::NativeConstruct();

    //報酬受け取るボタン
    if (m_RewardButton)
    {
        m_RewardButton->OnClicked.AddUniqueDynamic(
            this,
            &URestUI::OnRewardClicked
        );
    }

    // マップに戻るボタン
    if (m_ReturnMapButton)
    {
        m_ReturnMapButton->OnClicked.AddUniqueDynamic(
            this,
            &URestUI::OnReturnMapClicked
        );
    }
}

/// <summary>
/// 初期化関数
/// </summary>
void URestUI::Init(URestManager* _RestManager)
{
    m_RestManager = _RestManager;
}

/// <summary>
/// 報酬受け取るボタンの処理関数
/// </summary>
void URestUI::OnRewardClicked()
{
    if (!m_RestManager)
        return;

    m_RestManager->GetReward();
}

/// <summary>
/// マップに戻る
/// </summary>
void URestUI::OnReturnMapClicked()
{
    if (!m_RestManager)
        return;

    m_RestManager->EndRest();
}