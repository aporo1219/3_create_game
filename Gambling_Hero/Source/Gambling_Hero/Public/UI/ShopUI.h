// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Data/ShopData.h"
#include "ShopUI.generated.h"

class UTextBlock;
class UButton;
class UHorizontalBox;
class UShopItemUI;
class APlayerActor;
class AGamePlayerController;

/**
 * 
 */
UCLASS()
class GAMBLING_HERO_API UShopUI : public UUserWidget
{
	GENERATED_BODY()
	
private:
    //アイテム所持更新
    const int m_BUY_ITEM{ 1 };
    //メッセージ非表示時間
    const float m_HIDE_MESSAGE_TIME{ 2.0f };
    // PlayerController
    UPROPERTY()
    TObjectPtr<AGamePlayerController> m_PlayerController;
    //メッセージ非表示用タイマー
    FTimerHandle m_MessageTimerHandle;
protected:
    // 所持コイン
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> m_CoinText;

    // 商品一覧
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UHorizontalBox> m_ItemListBox;

    // 閉じるボタン
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> m_CloseButton;

    //メッセージ表示
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> m_MessageText;

    // 商品Widgetクラス
    UPROPERTY(EditDefaultsOnly, Category = "Shop")
    TSubclassOf<UShopItemUI> m_ShopItemWidgetClass;

    // ショップデータ
    UPROPERTY()
    TObjectPtr<UShopData> m_ShopData;

    // プレイヤー
    UPROPERTY()
    TObjectPtr<APlayerActor> m_Player;

protected:
    virtual void NativeConstruct() override;

    UFUNCTION()
    void OnCloseButtonClicked();

public:
    //初期化関数
    void InitShop(UShopData* _ShopData, APlayerActor* _Player);

    // Controller設定
    void SetPlayerController(AGamePlayerController* _Controller);

    //ショップ更新関数
    void UpdateShop();

    //商品の購入
    void BuyItem(UItemData* _ItemData, int32 _Price);

    //メッセージ表示関数
    void ShowMessage(const FText& _Message);

    //メッセージ非表示関数
    void HideMessage();
};
