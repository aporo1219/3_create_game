// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/MapData.h"

/// <summary>
/// マップの追加関数
/// </summary>
/// <returns></returns>
UMapMassData* UMapData::AddMapMass()
{
	UMapMassData* l_NewMass = 
		NewObject<UMapMassData>(this);

	l_NewMass->SetMassID(m_MapMasses.Num());
	//配列に追加
	m_MapMasses.Add(l_NewMass);

	return l_NewMass;
}

/// <summary>
/// マスの初期関数
/// </summary>
void UMapData::InitMass()
{
	//空にしとく
	m_MapMasses.Empty();

	//階層ごとのマスIDを保存
	TArray<TArray<int32>> l_Floors;

	//START
	UMapMassData* l_Start = AddMapMass();
	l_Start->SetMassType(EMapMassType::START);
	l_Start->SetFloor(0);
	l_Start->SetPosition(FVector2D(Constant::m_CREATE_MASS_POS_X, 0));

	//STARTの次からBOSSの前までを生成処理
	for (int32 l_Floor = 1; l_Floor <= Constant::m_MAX_MASS; l_Floor++)
	{
		TArray<int32> l_CurrentFloor;

		//一階層当たりに2～4個
		int32 l_MassNum = FMath::RandRange(Constant::m_MIN_MASS, Constant::m_MAX_MASS);
	
		for (int32 i = 0; i < l_MassNum; i++)
		{
			UMapMassData* l_Mass = AddMapMass();

			if (!l_Mass)
				continue;

			//種類をランダムに決定
			int32 l_RandomType =
				FMath::RandRange(0, m_MassTypes.Num() - Constant::m_RADOM);

			EMapMassType l_MassType = m_MassTypes[l_RandomType];

			l_Mass->SetMassType(m_MassTypes[l_RandomType]);
			l_Mass->SetFloor(l_Floor);

		   //敵の数を設定
			if (l_MassType == EMapMassType::BATTLE)
			{
				int32 l_EnemyNum = FMath::RandRange(Constant::m_CREATE_ENEMY_MIN, Constant::m_CREATE_ENEMY_MAX);
				l_Mass->SetEnemyNum(l_EnemyNum);
		    }

			//マスの位置設定
			float l_X = Constant::m_CREATE_MASS_POS_X+ 
				(i - (l_MassNum - Constant::m_CORRECTION_NUM) * Constant::m_CORRECTION_POS)
				* Constant::m_CREATE_MASS_POS_X;

			float l_Y = l_Floor * Constant::m_CREATE_MASS_POS_Y;
			
			l_Mass->SetPosition(FVector2D(l_X, l_Y));
			l_CurrentFloor.Add(l_Mass->GetMassID());
		}

		l_Floors.Add(l_CurrentFloor);
	}
	
	//ボス
	UMapMassData* l_Boss = AddMapMass();

	if (!l_Boss)
		return;

	l_Boss->SetMassType(EMapMassType::BOSS);
	l_Boss->SetFloor(Constant::m_MAX_MASS);
	l_Boss->SetPosition(FVector2D(Constant::m_CREATE_MASS_POS_X, (Constant::m_MAX_MASS + 1) * 150.0f));

	ConnectMass(l_Floors,l_Start,l_Boss);
}

/// <summary>
/// マス同士を接続
/// </summary>
void UMapData::ConnectMass(TArray<TArray<int32>> _Floors,
	UMapMassData* _Start,
	UMapMassData* _BossMass)
{
	TArray<int32> l_StartNext;

	//STARTマスから次の階層に接続
	for (int32 l_ID : _Floors[0])
	{
		l_StartNext.Add(l_ID);
	}

	_Start->SetMapMassIDs(l_StartNext);

	//各階層に接続
	for (int32 l_Floor = 0; l_Floor < _Floors.Num(); l_Floor++)
	{
		TArray<int32> l_NextFloor;

		//次の階層を取得
		if (l_Floor + 1 < _Floors.Num())
			l_NextFloor = _Floors[l_Floor + 1];
		else
			//最終回層の次にBOSSマスを配置
			l_NextFloor.Add(_BossMass->GetMassID());

		//次の階層に向かう接続先を設定
		for (int32 l_ID : _Floors[l_Floor])
		{
			UMapMassData* l_Mass = GetMapMass(l_ID);

			if (!l_Mass || l_NextFloor.Num() == 0)
				continue;

			TArray<int32> l_Connections;

			//一つ接続
			int32 l_FirsetIndex =
				FMath::RandRange(0, l_NextFloor.Num() - Constant::m_RADOM);

			l_Connections.Add(l_NextFloor[l_FirsetIndex]);

			//確率でもう一つ接続
			if (l_NextFloor.Num() >= Constant::m_MIN_MASS && FMath::RandBool())
			{
				int32 l_SecoundIndex =
					FMath::RandRange(0, l_NextFloor.Num() - Constant::m_RADOM);

				while (l_SecoundIndex == l_FirsetIndex)
				{
					l_SecoundIndex =
						FMath::RandRange(0, l_NextFloor.Num() - Constant::m_RADOM);
				}

				l_Connections.Add(l_NextFloor[l_SecoundIndex]);
			}
			l_Mass->SetMapMassIDs(l_Connections);
		}

		//次の階層の各マスに最低1つ接続
		for (int32 l_NextID : l_NextFloor)
		{
			bool l_IsIncoming = false;

			for (int32 l_ID : _Floors[l_Floor])
			{
				UMapMassData* l_Mass = GetMapMass(l_ID);

				if (l_Mass &&
					l_Mass->GetMassIDs().Contains(l_NextID))
				{
					l_IsIncoming = true;
					break;
				}
			}

			if (!l_IsIncoming)
			{
				int32 l_RandomSorce =
					FMath::RandRange(0, _Floors[l_Floor].Num() - Constant::m_RADOM);

				UMapMassData* l_Source =
					GetMapMass(_Floors[l_Floor][l_RandomSorce]);

				if (l_Source)
				{
					TArray<int32> l_Connections =
						l_Source->GetMassIDs();

					l_Connections.Add(l_NextID);
					l_Source->SetMapMassIDs(l_Connections);
				}
			}
		}
	}
}

/// <summary>
/// マス取得関数
/// </summary>
/// <param name="_ID"></param>
/// <returns></returns>
UMapMassData* UMapData::GetMapMass(int32 _ID)const
{
	//マップのマス分見、引数のマスIDがあるかチェック
	//なかったらnullptrを返す
	for (UMapMassData* l_Mass : m_MapMasses)
	{
		if (l_Mass && l_Mass->GetMassID() == _ID)
		{
			return l_Mass;
		}
	}
	return nullptr;
}