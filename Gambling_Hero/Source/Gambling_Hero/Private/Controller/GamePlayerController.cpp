// Fill out your copyright notice in the Description page of Project Settings.


#include "Controller/GamePlayerController.h"
#include "Actor/RestSpawner.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"

void AGamePlayerController::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Warning, TEXT("GamePlayerController BeginPlay Called"));

	//マウスカーソル表示
	bShowMouseCursor = true;

	//UIをクリックさせる
	SetInputMode(FInputModeGameAndUI());

	//カメラの初期化
	InititalizeCamera();

	ChangeCamera(ECameraType::MAP);

	//BattleManagerの取得
	m_BattleManager = Cast<ABattleManager>(
		UGameplayStatics::GetActorOfClass(
			GetWorld(),
			ABattleManager::StaticClass()
		)
	);

	//MapManagerを取得
	m_MapManager = Cast<AMapManager>(
		UGameplayStatics::GetActorOfClass(
			GetWorld(), AMapManager::StaticClass()
		)
	);

	//ResultManagerを取得
	m_ResultManager = Cast<AResultManager>(
		UGameplayStatics::GetActorOfClass(
			GetWorld(), AResultManager::StaticClass()
		)
	);

	//休憩所スポナー取得
	if (!m_RestSpawnerClass)
	{
		UE_LOG(LogTemp, Error, TEXT("RestSpawnerClass is NULL"));
		return;
	}

	m_RestSpawner = GetWorld()->SpawnActor<ARestSpawner>(
		m_RestSpawnerClass,
		FVector::ZeroVector,
		FRotator::ZeroRotator
	);

	if (!m_RestSpawner)
	{
		UE_LOG(LogTemp, Error, TEXT("RestSpawner Spawn Failed"));
		return;
	}

	if (!m_RestSpawner)
	    return;
	
	if (m_RestSpawner)
	{
		UE_LOG(LogTemp, Warning,
			TEXT("取得したRestSpawner : %s"),
			*m_RestSpawner->GetName());

		UE_LOG(LogTemp, Warning,
			TEXT("Spawner Class : %s"),
			*m_RestSpawner->GetClass()->GetName());
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("RestSpawner is NULL"));
	}
	//RestManagerを生成
	m_RestManager = NewObject<URestManager>(this);

	if (!m_MapManager || !m_BattleManager || !m_ResultManager
		|| !m_RestManager)
		return;

	//バトル
	m_BattleWidget = CreateWidget<UBattleUI>(
		this,
		m_BattleWidgetClass
	);

	//マップ
	m_MapWidget = CreateWidget<UMapUI>(
		this,
		m_MapWidgetClass
	);

	//リザルト
	m_ResultlWidget = CreateWidget<UResultUI>(
		this,
		m_ResultWidgetClass
	);
	
	//宝箱
	m_ChestWidget = CreateWidget<UChestUI>(
		this,
		m_ChestWidgetClass
	);

	//店
	m_ShopWidget = CreateWidget<UShopUI>(
		this,
		m_ShopWidgetClass
	);

	//休憩所
	m_RestWidget = CreateWidget<URestUI>(
		this,
		m_RestWidgetClass
	);

	if (m_MapWidget)
	{ 
		//マップマネージャーを渡す
		m_MapWidget->InitializeMap(m_MapManager);
		m_MapWidget->AddToViewport(Constant::m_UI_PRI);
	}
	
	if (m_ResultlWidget)
	{
		m_ResultlWidget->AddToViewport(Constant::m_UI_PRI);
		m_ResultlWidget->SetVisibility(ESlateVisibility::Collapsed);

		// ResultManagerにUIを渡す
		m_ResultManager->SetResultUI(m_ResultlWidget);
	}

	if (m_ChestWidget)
	{
		m_ChestWidget->AddToViewport(Constant::m_UI_PRI);
		m_ChestWidget->SetVisibility(ESlateVisibility::Collapsed);

		//Controllerを渡す
		m_ChestWidget->SetPlayerController(this);
	}

	if (m_ShopWidget)
	{
		m_ShopWidget->AddToViewport(Constant::m_UI_PRI);
		m_ShopWidget->SetVisibility(ESlateVisibility::Collapsed);

		m_ShopWidget->SetPlayerController(this);
	}

	if (m_RestWidget)
	{
		m_RestWidget->AddToViewport(Constant::m_UI_PRI);

		m_RestWidget->SetVisibility(
			ESlateVisibility::Collapsed
		);

		//RestManagerを渡す
		m_RestWidget->Init(m_RestManager);
	}

	//UIマネジャーも追加
	m_BattleUIManager = NewObject<UBattleUIManager>(this);

	if (!m_BattleUIManager)
		return;

	//UIマネージ-の接続
	m_BattleUIManager->Initialize(m_BattleWidget);

	if (m_BattleManager && m_BattleUIManager)
	{
		m_BattleManager->SetBattleUIManager(m_BattleUIManager);
		m_BattleManager->SetResultManager(m_ResultManager);
		//UI接続後に初期表示
		m_BattleManager->UpdateBattleUI();
	}

}

/// <summary>
/// カメラの初期化
/// </summary>
void AGamePlayerController::InititalizeCamera()
{
	//カメラの生成
	m_Camera = GetWorld()->SpawnActor<ACameraActor>(
		ACameraActor::StaticClass(),
		FVector::ZeroVector,
		FRotator::ZeroRotator
	);

	//カメラの可否
	if (!m_Camera)
		return;

	//カメラを有効化
	SetViewTarget(m_Camera);
}

/// <summary>
/// バトルUIのボタンから攻撃処理を呼び出す
/// </summary>
void AGamePlayerController::CallAttackBattleUI()
{
	if (!m_BattleManager)
	{
		UE_LOG(LogTemp, Warning, TEXT("No_BattleManager"));
		return;
	}

	//攻撃処理実行
	m_BattleManager->RequestPlayerAction(EPlayerAction::ATTACK);
}

/// <summary>
/// バトルUIのボタンから防御処理を呼び出す
/// </summary>
void AGamePlayerController::CallDefenseBattleUI()
{
	if (!m_BattleManager)
	{
		UE_LOG(LogTemp, Warning, TEXT("No_BattleManager"));
		return;
	}

	//防御処理実行
	m_BattleManager->RequestPlayerAction(EPlayerAction::DEFENSE);
}

/// <summary>
/// バトルUIのボタンからベット処理を呼び出す
/// </summary>
void AGamePlayerController::CallGambleUI()
{
	if (!m_BattleManager)
	{
		UE_LOG(LogTemp, Warning, TEXT("No_BattleManager"));
		return;
	}

	//ベット処理をbattlemanagerに依頼
	m_BattleManager->RequestBet();
}

/// <summary>
/// バトルUIのボタンからベットしない処理を呼び出す
/// </summary>
void AGamePlayerController::CallNoGambleUI()
{
	if (!m_BattleManager)
	{
		UE_LOG(LogTemp, Warning, TEXT("No_BattleManager"));
		return;
	}

	//ベット処理をbattlemanagerに依頼
	m_BattleManager->ConfirmedPlayerAction();
}

/// <summary>
/// それぞれのマス実行関数
/// </summary>
/// <param name="_MassType"></param>
void AGamePlayerController::ExecuteMapEvent(EMapMassType _MassType,
	int32 _EnemyNum)
{
	switch (_MassType)
	{
    //バトル
	case EMapMassType::BATTLE:
		//マップUIを非表示
		HideMapUI();

		//カメラ切り換え
		ChangeCamera(ECameraType::BATTLE);

		//バトルUI表示
		if (m_BattleWidget)
		{
			m_BattleWidget->SetVisibility(
				ESlateVisibility::Visible
			);

			m_BattleWidget->AddToViewport(Constant::m_UI_PRI);
		}

		//バトル開始
		if (m_BattleManager)
		{
			m_BattleManager->StartBattle(_EnemyNum);
		}

		break;

		//宝箱マス
	case EMapMassType::TREASURE:
		UE_LOG(LogTemp, Warning, TEXT("TREASURE Event Called"));

		HideMapUI();
		ChangeCamera(ECameraType::TREASURE);

		if (!m_BattleManager)
		{
			UE_LOG(LogTemp, Error, TEXT("BattleManager is Null"));
			return;
		}

		if (!m_ChestWidget)
		{
			UE_LOG(LogTemp, Error, TEXT("ChestWidget is Null"));
			return;
		}

		m_Player = m_BattleManager->GetPlayer();

		if (!m_Player)
		{
			UE_LOG(LogTemp, Error, TEXT("Player is Null"));
			return;
		}

		if (!m_ChestData)
		{
			UE_LOG(LogTemp, Error, TEXT("ChestData is Null"));
			return;
		}

		m_ChestWidget->InitChest(m_ChestData, m_Player);

		m_ChestWidget->SetVisibility(ESlateVisibility::Visible);

		UE_LOG(LogTemp, Warning, TEXT("ChestWidget Visible"));
		break;

		//店マス
	case EMapMassType::SHOP:
		// マップUIを非表示
		HideMapUI();

		// カメラ切り替え
		ChangeCamera(ECameraType::SHOP);

		if (!m_ShopWidget || !m_BattleManager)
			return;

		// プレイヤー取得
		m_Player = m_BattleManager->GetPlayer();

		if (!m_Player || !m_ShopData)
			return;

		// ショップ初期化
		m_ShopWidget->InitShop(
			m_ShopData,
			m_Player
		);

		// ショップ表示
		m_ShopWidget->SetVisibility(
			ESlateVisibility::Visible
		);

		break;

		//休憩所マス
	case EMapMassType::REST:
		// マップUIを非表示
		HideMapUI();

		// 休憩カメラに切り替え
		ChangeCamera(ECameraType::REST);

		// プレイヤー取得
		m_Player = m_BattleManager->GetPlayer();

		// 休憩開始
		m_RestManager->StartRest(m_Player,this,m_RestSpawner);

		// 休憩UI表示
		m_RestWidget->SetVisibility(
			ESlateVisibility::Visible
		);

		break;
	}
}

/// <summary>
/// マップUIを表示
/// </summary>
void AGamePlayerController::ShowMapUI()
{
	if (m_MapWidget)
	{
		m_MapWidget->SetVisibility(
			ESlateVisibility::Visible
		);
	}
}

/// <summary>
/// マップUIを非表示
/// </summary>
void AGamePlayerController::HideMapUI()
{
	if (m_MapWidget)
	{
		m_MapWidget->SetVisibility(
			ESlateVisibility::Collapsed
		);
	}
}

/// <summary>
/// カメラの変更関数
/// </summary>
/// <param name="_Type"></param>
void AGamePlayerController::ChangeCamera(ECameraType _Type)
{
	if (!m_Camera)
		return;

	FVector l_CameraLoc;
	FRotator l_CameraRot;

	//場面
	switch (_Type)
	{
	case ECameraType::MAP:
		l_CameraLoc = FVector(0.0f, 0.0f, 1500.0f);
		l_CameraRot = FRotator(-90.0f, 0.0f, 0.0f);
		break;

	case ECameraType::BATTLE:

		l_CameraLoc = FVector(0.0f, -650.0f, 700.0f);
		l_CameraRot = FRotator(-40.0f, 35.0f, 0.0f);
		break;

	case ECameraType::TREASURE:

		l_CameraLoc = FVector(0.0f, -650.0f, 700.0f);
		l_CameraRot = FRotator(-40.0f, 35.0f, 0.0f);
		break;

	case ECameraType::SHOP:

		l_CameraLoc = FVector(0.0f, -650.0f, 700.0f);
		l_CameraRot = FRotator(-40.0f, 35.0f, 0.0f);
		break;

	case ECameraType::REST:

		l_CameraLoc = FVector(0.0f, -650.0f, 700.0f);
		l_CameraRot = FRotator(-40.0f, 35.0f, 0.0f);
		break;
	}

	//カメラの位置変更
	m_Camera->SetActorLocation(l_CameraLoc);
	m_Camera->SetActorRotation(l_CameraRot);

	//カメラの切り換え
	SetViewTargetWithBlend(m_Camera, Constant::m_CHANGE_CAMERA_SPEED);
}

/// <summary>
/// 宝箱UIを閉じる関数
/// </summary>
void AGamePlayerController::CloseChestUI()
{
	//宝箱UIを非表示
	if (m_ChestWidget)
		m_ChestWidget->SetVisibility(
			ESlateVisibility::Collapsed
		);

	//マップカメラに戻す
	ChangeCamera(ECameraType::MAP);

	//マップUIを再表示
	ShowMapUI();
}

/// <summary>
/// ショップUIを閉じる関数
/// </summary>
void AGamePlayerController::CloseShopUI()
{
	// ショップ非表示
	if (m_ShopWidget)
	{
		m_ShopWidget->SetVisibility(
			ESlateVisibility::Collapsed
		);
	}

	// カメラをマップに戻す
	ChangeCamera(ECameraType::MAP);

	//マップUIを再表示
	ShowMapUI();
}

/// <summary>
/// ショップUIを閉じる関数
/// </summary>
void AGamePlayerController::CloseRestUI()
{
	// ショップ非表示
	if (m_RestWidget)
	{
		m_RestWidget->SetVisibility(
			ESlateVisibility::Collapsed
		);
	}

	// カメラをマップに戻す
	ChangeCamera(ECameraType::MAP);

	//マップUIを再表示
	ShowMapUI();
}