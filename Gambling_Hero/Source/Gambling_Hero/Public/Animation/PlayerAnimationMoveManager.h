// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Other/Constant.h"
#include "PlayerAnimationMoveManager.generated.h"

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class GAMBLING_HERO_API UPlayerAnimationMoveManager : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPlayerAnimationMoveManager();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

protected:
	//走るアニメーション
	//UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	//TObjectPtr<UAnimMontage> m_RunMontage;

private:
	//移動開始位置
	FVector m_StartLoc;
	//移動終了位置
	FVector m_GoalLoc;
	//移動時間
	float m_MoveSpeed{ 0.0f };
	//移動経過時間
	float m_ElapsedTime{ 0.0f };
	//移動中か
	bool m_IsMoving{ false };
	//最初の位置を保存
	FVector m_SaveStartLoc;
public:	
	//移動関数
	void StartMove(FVector _GoalLoc);
	//元に戻る
	void ReturnStartLoc();
	//走るアニメーション再生
	//void PlayPlayerRun(USkeletalMeshComponent* _Mesh);
	//走るアニメーションストップ
	//void StopPlayerRun(USkeletalMeshComponent* _Mesh);
	//変数の初期化関数
	void InitVariable();
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	//取得関数
	bool GetIsMove() const { return m_IsMoving; };
	FVector GetStartLoc() const { return m_StartLoc; }
};
