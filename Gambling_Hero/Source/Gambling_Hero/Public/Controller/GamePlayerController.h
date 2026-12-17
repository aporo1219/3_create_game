// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Manager/BattleManager.h"
#include "Manager/MapManager.h"
#include "Manager/ResultManager.h"
#include "Manager/RestManager.h"
#include "UI_Manager/BattleUIManager.h"
#include "UI/MapUI.h"
#include "UI/ChestUI.h"
#include "UI/ShopUI.h"
#include "UI/RestUI.h"
#include "Data/ChestBox.h"
#include "Data/ShopData.h"
#include "Other/Constant.h"
#include "Other/CameraType.h"
#include "Camera/CameraActor.h"
#include "GamePlayerController.generated.h"

class UUSerWidget;
class APlayerActor;
class ARestSpawner;

/**
 * 
 */
UCLASS()
class GAMBLING_HERO_API AGamePlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

private:
	//戦闘管理クラス
	UPROPERTY()
	TObjectPtr<ABattleManager> m_BattleManager;
	//マップ管理クラス
	UPROPERTY()
	TObjectPtr<AMapManager> m_MapManager;
	//リザルト管理クラス
	UPROPERTY()
	TObjectPtr<AResultManager> m_ResultManager;
	//休憩所管理クラス
	UPROPERTY()
	TObjectPtr<URestManager> m_RestManager;
	//バトルUIウィジェットクラス
	UPROPERTY(EditDefaultsOnly,Category = "UI")
	TSubclassOf<UUserWidget> m_BattleWidgetClass;
	//マップUIウィジェットクラス
	UPROPERTY(EditDefaultsOnly,Category = "UI")
	TSubclassOf<UMapUI> m_MapWidgetClass;
	//リザルトUIウィジェットクラス
	UPROPERTY(EditDefaultsOnly,Category = "UI")
	TSubclassOf<UResultUI> m_ResultWidgetClass;
	//宝箱UIウィジェットクラス
	UPROPERTY(EditDefaultsOnly,Category = "UI")
	TSubclassOf<UChestUI> m_ChestWidgetClass;
	//ショップUIウィジェットクラス
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UShopUI> m_ShopWidgetClass;
	//休憩所UIウィジェットクラス
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<URestUI> m_RestWidgetClass;
	//生成したバトルUIウィジェット
	UPROPERTY()
	TObjectPtr<UBattleUI> m_BattleWidget;
	//生成したマップUIウィジェット
	UPROPERTY()
	TObjectPtr<UMapUI> m_MapWidget;
	//生成したリザルトUIウィジェット
	UPROPERTY()
	TObjectPtr<UResultUI> m_ResultlWidget;
	//生成した宝箱UIウィジェットクラス
	UPROPERTY()
	TObjectPtr<UChestUI>m_ChestWidget;
	//生成したショップUIウィジェットクラス
	UPROPERTY()
	TObjectPtr<UShopUI>m_ShopWidget;
	//生成した休憩所UIウィジェットクラス
	UPROPERTY()
	TObjectPtr<URestUI>m_RestWidget;
	//UI管理クラス
	UPROPERTY()
	TObjectPtr<UBattleUIManager> m_BattleUIManager;
	//カメラオブジェクト
	UPROPERTY()
	TObjectPtr<ACameraActor> m_Camera;
	//宝箱報酬データ
	UPROPERTY(EditDefaultsOnly, Category = "Treasure")
	TObjectPtr<UChestBox> m_ChestData;
	//ショップデータ
	UPROPERTY(EditDefaultsOnly, Category = "Shop")
	TObjectPtr<UShopData> m_ShopData;
	//アイテムを受け取るプレイヤー
	UPROPERTY()
	TObjectPtr<APlayerActor> m_Player;
	UPROPERTY(EditDefaultsOnly, Category = "Rest")
	TSubclassOf<ARestSpawner> m_RestSpawnerClass;
	//休憩所スポナー
	UPROPERTY()
	TObjectPtr<ARestSpawner> m_RestSpawner;
public:
	//UIのボタンから呼び出し
	UFUNCTION(BlueprintCallable,Category ="UI")
	void CallAttackBattleUI();
	UFUNCTION(BlueprintCallable, Category = "UI")
	void CallDefenseBattleUI();
	UFUNCTION(BlueprintCallable,Category = "UI")
	void CallGambleUI();
	UFUNCTION(BlueprintCallable,Category = "UI")
	void CallNoGambleUI();
	//マスイベント実行
	UFUNCTION()
	void ExecuteMapEvent(EMapMassType _MassType,int32 _EnemyNum);
	//マップUIの非表示
	void HideMapUI();
	//マップUIの表示
	void ShowMapUI();
	//カメラ切り換え
	void ChangeCamera(ECameraType _Type);
	//カメラの初期化
	void InititalizeCamera();
	//チェストUIを閉じる
	UFUNCTION()
	void CloseChestUI();
	//ショップUIを閉じる
	UFUNCTION()
	void CloseShopUI();
	//休憩場を閉じる
	UFUNCTION()
	void CloseRestUI();
};