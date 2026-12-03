// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Data/MapMassData.h"
#include "Other/Constant.h"
#include "UMapMassUI.generated.h"

class UButton;
class UTextBlock;
class AMapManager;
class UMapUI;

/**
 * 
 */
UCLASS()
class GAMBLING_HERO_API UUMapMassUI : public UUserWidget
{
	GENERATED_BODY()
	
private:
	//敵の数
	int32 m_EnemyNum{ 0 };
protected:
	//マスのボタン
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> m_MassButton;

   //マスのテキスト
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> m_MassText;

	//マップマネージャー
	UPROPERTY()
	TObjectPtr<AMapManager> m_MapManager;

	//マップUI
	UPROPERTY()
	TObjectPtr<UMapUI> m_MapUI;

	//マスID
	UPROPERTY()
	int32 m_MassID{-1};

	//マスの種類
	UPROPERTY()
	EMapMassType m_MassType{ EMapMassType::NONE };

	//ボタンクリック時
	UFUNCTION()
	void OnMassClicked();

public:
	//マスの初期化
	void InitializeMass(
		UMapMassData* _MassData,
		AMapManager* _Manager,
		UMapUI* _MapUI
	);

	//移動可能状態更新
	void UpdateMoveState();
};
