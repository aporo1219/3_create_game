// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ItemSlotUI.generated.h"

class UButton;
class UTextBlock;
class UItemData;
class APlayerActor;

UCLASS()
class GAMBLING_HERO_API UItemSlotUI : public UUserWidget
{
	GENERATED_BODY()
		
	protected:
		//アイテム使用ボタン
		UPROPERTY(meta = (BindWidget))
		TObjectPtr<UButton> m_ItemButton;
		//アイテム名
		UPROPERTY(meta = (BindWidget))
		TObjectPtr<UTextBlock> m_ItemNameText;
		//取得数
		UPROPERTY(meta = (BindWidget))
		TObjectPtr<UTextBlock> m_ItemNumText;
	
	private:
		//表示するアイテム
		UPROPERTY()
		TObjectPtr<UItemData> m_ItemData;
	
		//使用するプレイヤー
		UPROPERTY()
		TObjectPtr<APlayerActor> m_Player;
	public:
		//アイテム枠初期化
		void InitItem(UItemData* _Item, int32 _ItemNum, APlayerActor* _Player);

protected:
	virtual void NativeConstruct() override;
	
	//アイテム使用処理
	UFUNCTION()
	void OnItemButtonClicked();
};