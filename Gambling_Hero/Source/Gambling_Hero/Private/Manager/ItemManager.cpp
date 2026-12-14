// Fill out your copyright notice in the Description page of Project Settings.


#include "Manager/ItemManager.h"

// Sets default values for this component's properties
UItemManager::UItemManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UItemManager::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UItemManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

/// <summary>
/// アイテムの追加
/// </summary>
/// <param name="_Item">取得したアイテム</param>
/// <param name="_Count">取得数</param>
void UItemManager::AddItem(UItemData* _Item, int32 _Count)
{
	//アイテムを取得できなかった場合
	if (!_Item || _Count <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("No_Item"));
		return;
	}

	TArray<FCItemInventInf>& l_ItemList =
		m_PlayerData->GetItemList();

	//同じアイテムの個数を増やす
	for (FCItemInventInf& l_Invent : l_ItemList)
	{
		if (l_Invent.s_ItemData == _Item)
		{
			l_Invent.s_ItemNum += _Count;
			return;
		}
	}

	//入手したアイテム情報を格納
	FCItemInventInf l_NewItem;
	l_NewItem.s_ItemData = _Item;
	l_NewItem.s_ItemNum = _Count;
	//入手したアイテムをインベントリに追加
	l_ItemList.Add(l_NewItem);
}

/// <summary>
/// アイテムを使用したか
/// </summary>
/// <param name="_Item">使うアイテム</param>
/// <returns></returns>
bool UItemManager::UsingItem(UItemData* _Item)
{
	//アイテムを使っていない場合
	if (!_Item)
	{
		UE_LOG(LogTemp, Warning, TEXT("No_ItemUsed"));
		return false;
	}

	TArray<FCItemInventInf>& l_ItemList =
		m_PlayerData->GetItemList();


    //アイテムを使用時にアイテムリストの数を減らす
	for (int32 i = 0; i < l_ItemList.Num(); ++i)
	{
		if (l_ItemList[i].s_ItemData == _Item &&
			l_ItemList[i].s_ItemNum > 0)
		{
			//使用したアイテムが0じゃない場合

			//個数を減らす
			--l_ItemList[i].s_ItemNum;

			if (l_ItemList[i].s_ItemNum == 0)
			{
				//アイテムの個数が0の場合

				//そのアイテムをリストから削除
				l_ItemList.RemoveAt(i);
			}

			return true;
		}
	}

	return false;
}

/// <summary>
/// アイテムの所持数を取得関数
/// </summary>
/// <param name="_Item">対象のアイテムデータ</param>
/// <returns></returns>
int32 UItemManager::GetItemNum(UItemData* _Item)const
{
	TArray<FCItemInventInf>& l_ItemList =
		m_PlayerData->GetItemList();

	//アイテムリストを見て対象のアイテムの所持数を返す
	for (const FCItemInventInf& l_Invent : l_ItemList)
	{
		if (l_Invent.s_ItemData == _Item)
		{
			return l_Invent.s_ItemNum;
		}
	}

	return 0;
}

/// <summary>
/// プレイヤーセット関数
/// </summary>
/// <param name="_Data"></param>
void UItemManager::SetPlayerData(UPlayerData* _PlayerData)
{
	if (!_PlayerData)
		return;

	m_PlayerData = _PlayerData;
}