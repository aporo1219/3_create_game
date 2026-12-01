// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/PlayerAnimationMoveManager.h"

// Sets default values for this component's properties
UPlayerAnimationMoveManager::UPlayerAnimationMoveManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void UPlayerAnimationMoveManager::BeginPlay()
{
	Super::BeginPlay();

}

/// <summary>
/// 移動開始関数
/// </summary>
/// <param name="_GoalLoc"></param>
void UPlayerAnimationMoveManager::StartMove(FVector _GoalLoc)
{
	//親を探す
	AActor* l_Parent = GetOwner();

	if (!l_Parent)
		return;

	//位置の取得
	m_StartLoc = l_Parent->GetActorLocation();
	//スタート位置を保存
	m_SaveStartLoc = l_Parent->GetActorLocation();
	//敵までの方向ベクトル
	FVector l_Direction =
		_GoalLoc - m_StartLoc;

	//ベクトルの長さを計算
	float l_Distance = l_Direction.Size();

	if (l_Distance <= Constant::m_ATTACK_SPOT)
		return;

	//Z座標固定
	l_Direction.Z = 0.0f;

	//正規化
	l_Direction.Normalize();

	//敵の手前150離れた距離
	m_GoalLoc =
		_GoalLoc - l_Direction * Constant::m_ATTACK_SPOT;

	InitVariable();
}

/// <summary>
/// 元の位置に戻す
/// </summary>
void UPlayerAnimationMoveManager::ReturnStartLoc()
{
	AActor* l_Parent = GetOwner();

	if (!l_Parent)
		return;

	//移動スタート位置を更新
	m_StartLoc = l_Parent->GetActorLocation();
	//戻る位置
	m_GoalLoc = m_SaveStartLoc;

	InitVariable();
}

/// <summary>
/// 走るアニメーション再生
/// </summary>
//void UPlayerAnimationMoveManager::PlayPlayerRun(
//	USkeletalMeshComponent* _Mesh)
//{
//	if (!_Mesh || !m_RunMontage)
//		return;
//
//	UAnimInstance* l_AnimIns = _Mesh->GetAnimInstance();
//
//	if (!l_AnimIns)
//		return;
//
//	l_AnimIns->Montage_Stop(Constant::m_ANIM_STOP_POINT, m_RunMontage);
//}

// Called every frame
void UPlayerAnimationMoveManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!m_IsMoving)
		return;

	AActor* l_Parent = GetOwner();

	if (!l_Parent)
		return;

	m_ElapsedTime += DeltaTime;

	//スピード
	float l_Alpa = FMath::Clamp(
		m_ElapsedTime / m_MoveSpeed, 0.0f, Constant::m_PLAYER_ALPHA_TIME
	);

	//位置
	FVector l_NewLoc = FMath::Lerp(
		m_StartLoc, m_GoalLoc, l_Alpa
	);

	l_Parent->SetActorLocation(l_NewLoc);

	if (l_Alpa >= Constant::m_PLAYER_ALPHA_TIME)
	{
		m_IsMoving = false;
	}
}

/// <summary>
/// 変数の初期化関数
/// </summary>
void UPlayerAnimationMoveManager::InitVariable()
{
	m_MoveSpeed = 0.5f;
	m_ElapsedTime = 0.0f;
	m_IsMoving = true;
}