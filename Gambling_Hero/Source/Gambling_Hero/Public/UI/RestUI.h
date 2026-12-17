// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RestUI.generated.h"

class UButton;
class URestManager;

/**
 * 
 */
UCLASS()
class GAMBLING_HERO_API URestUI : public UUserWidget
{
    GENERATED_BODY()

protected:

    virtual void NativeConstruct() override;

    //報酬を受け取る
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> m_RewardButton;

    // マップに戻るボタン
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> m_ReturnMapButton;

private:

    UPROPERTY()
    TObjectPtr<URestManager> m_RestManager;

public:

    // 初期化
    void Init(URestManager* _RestManager);

    // ボタン処理
    UFUNCTION()
    void OnRewardClicked();

    UFUNCTION()
    void OnReturnMapClicked();
};