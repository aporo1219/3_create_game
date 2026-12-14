// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/ItemData.h"
#include "Data/PlayerData.h"
#include "ItemManager.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class GAMBLING_HERO_API UItemManager : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UItemManager();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
protected:
	//プレイヤーデータ
	UPROPERTY()
	TObjectPtr<UPlayerData> m_PlayerData;

public:
	//ゲット関数
	int32 GetItemNum(UItemData* _Item) const;
	// プレイヤーデータの設定
	void SetPlayerData(UPlayerData* _PlayerData);
	//アイテムの追加(必ずアイテムは1増えるため引数の段階で1をデフォルト化している)
	void AddItem(UItemData* _Data, int32 _Count = 1);
	//アイテムの使用
	bool UsingItem(UItemData* _Item);
};
