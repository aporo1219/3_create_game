// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Manager/DiseManager.h"
#include "Manager/ItemManager.h"
#include "Other/Constant.h"
#include "Components/SkeletalMeshComponent.h"
#include "Animation/PlayerAnimationManager.h"
#include "Animation/PlayerAnimationMoveManager.h"
#include "Player/PlayerITemEffect.h"
#include "PlayerActor.generated.h"

class UPlayerData;

UCLASS()
class GAMBLING_HERO_API APlayerActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APlayerActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:
	//プレイヤーの3Dモデル
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category = "Player",
		meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USkeletalMeshComponent> m_PlayerMesh;
protected:
	//最大HP
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category = "Player")
	int32 m_MaxHP = 100;
	//現在のHP
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category = "Player")
	int32 m_CurrentHP = 100;
	//所持金
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category = "Player")
	int32 m_Money{100};
	//サイコロ管理クラス
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category = "Player")
	TObjectPtr<UDiseManager> m_DiceInventory;
	//アイテム管理クラス
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category = "Player")
	TObjectPtr<UItemManager> m_ItemInventory;
	//アニメーションの管理
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Manager")
	TObjectPtr<UPlayerAnimationManager> m_AnimationManager;
	//移動管理
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Manager")
	TObjectPtr<UPlayerAnimationMoveManager> m_AnimMoveManager;
	//アイテム効果管理クラス
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category = "Manager",
		meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UPlayerItemEffect> m_ItemEffectManager;
	//プレイヤーデータ
	  // プレイヤーデータ
	UPROPERTY()
	TObjectPtr<UPlayerData> m_PlayerData;
public:
	//取得関数
	int32 GetCurrentHP() const { return m_CurrentHP; };
	int32 GetMoney() const { return m_Money; };
	int32 GetMaxHP() const { return m_MaxHP; };

	//プレイヤーのアニメーションマネジャー
	UPlayerAnimationManager* GetAnimationManager() const
	{ return m_AnimationManager;}
	//プレイヤーメッシュ取得
	USkeletalMeshComponent* GetPlayerMesh() const
	{ return m_PlayerMesh; }
	//移動管理取得
	UPlayerAnimationMoveManager* GetMovementAnimManager() const
	{return m_AnimMoveManager;	}
	//アイテムマネージャー取得
	UItemManager* GetItemInventory() const 
	{return m_ItemInventory;}
	//アイテム効果マネージャー取得関数
	UPlayerItemEffect* GetItemEffectManager() const
	{return m_ItemEffectManager;}

	//ダメージ関数
	void ApplyDamage(int32 _Damage);
	//お金の増減関数
	void ChangeMoney(int32 _Amount);
	//回復関数
	void HealHP(int32 _Amount);
	//サイコロの処理関数
	int32 DiceProcess();
	//アイテムの使用
	bool UseItem(UItemData* _Item);
	//ベット可否
	bool CanBet() const { return m_Money >= Constant::m_Bet_Value; };
    //コインの支払い
	bool PayMoney(int32 _Amount);
};
