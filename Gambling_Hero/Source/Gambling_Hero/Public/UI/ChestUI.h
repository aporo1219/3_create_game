// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Other/Constant.h"
#include "ChestUI.generated.h"

class UButton;
class UTextBlock;
class UImage;
class UItemData;
class UChestBox;
class APlayerActor;
class AGamePlayerController;

/**
 * 
 */
UCLASS()
class GAMBLING_HERO_API UChestUI : public UUserWidget
{
	GENERATED_BODY()
	
protected:
    // 宝箱画像
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UImage> m_ChestImage;

    // 開けるボタン
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> m_OpenButton;

    // 閉じるボタン
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> m_CloseButton;

    // 報酬名
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> m_RewardNameText;

    // 説明文
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> m_RewardDescriptionText;

    //宝箱データ
    UPROPERTY()
    TObjectPtr<UChestBox> m_ChestData;
    //プレイヤー
    UPROPERTY()
    TObjectPtr<APlayerActor> m_Player;
    //プレイヤーコントローラー
    UPROPERTY()
    TObjectPtr<AGamePlayerController> m_PlayerController;

private:
    const int m_ITEM_NUM{ 1 };
protected:
    virtual void NativeConstruct() override;

    //開けるボタン押したときの処理関数
    UFUNCTION()
    void OnOpenButtonClicked();

    //閉じるボタン押した時の処理関数
    UFUNCTION()
    void OnCloseButtonClicked();

public:
    //初期化関数
    void InitChest(UChestBox* _Data, APlayerActor* _Player);
    //報酬を見せる
    void ShowReward(const FText& _Name, const FText& _Description);
    //プレイヤーコントローラーセット関数
    void SetPlayerController(AGamePlayerController* _Controller);
};
