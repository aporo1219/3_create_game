// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/PlayerAnimationManager.h"
#include "Components/SkeletalMeshComponent.h"
#include "Animation/AnimInstance.h"

// Sets default values for this component's properties
UPlayerAnimationManager::UPlayerAnimationManager()
{
	PrimaryComponentTick.bCanEverTick = false;
}

/// <summary>
/// 攻撃アニメーション再生
/// </summary>
/// <param name="_Mesh"></param>
void UPlayerAnimationManager::PlayAttackAnim(USkeletalMeshComponent* _Mesh)
{
	UAnimInstance* l_AnimIns = _Mesh->GetAnimInstance();

	m_IsPlayingAttack = true;

	l_AnimIns->Montage_Play(m_AttackMontage);

	//アニメーション終了の通知
	FOnMontageEnded l_EndDelegate;

	l_EndDelegate.BindUObject(
		this,
		&UPlayerAnimationManager::OnAttackAnimEnd
	);

	l_AnimIns->Montage_SetEndDelegate(
		l_EndDelegate,
		m_AttackMontage
	);
}

/// <summary>
/// ガードアニメーション再生
/// </summary>
/// <param name="_Mesh"></param>
void UPlayerAnimationManager::PlayDefenceAnim(USkeletalMeshComponent* _Mesh)
{
	//すでにガード中なら再生しない
	if (m_IsPlayingDefence)
		return;

    UAnimInstance* l_AnimIns = General(_Mesh, m_GuardMontage);
 
	//ガード中なら再生しない
	if (l_AnimIns->Montage_IsPlaying(m_GuardMontage))
		return;

	//ガードアニメーション再生
	float l_Result = l_AnimIns->Montage_Play(m_GuardMontage);

	if (l_Result <= 0.0f)
		return;

	//Defaultセレクションをループさせる
	l_AnimIns->Montage_SetNextSection(
		FName(TEXT("Default")),
		FName(TEXT("Default")),
		m_GuardMontage
	);

	//ガード中にする
	m_IsPlayingDefence = true;
}

/// <summary>
/// 死亡アニメーション
/// </summary>
/// <param name="_Mesh"></param>
void UPlayerAnimationManager::PlayDeathAnim(USkeletalMeshComponent* _Mesh)
{
	UAnimInstance* l_AnimIns = General(_Mesh, m_DeathMontage);

	l_AnimIns->Montage_Play(m_DeathMontage);
}
/// <summary>
/// 攻撃モーション終了通知関数
/// </summary>
/// <param name="_Montage"></param>
/// <param name="_Interrupted"></param>
void UPlayerAnimationManager::OnAttackAnimEnd(
	UAnimMontage* _Montage,
	bool _Interrupted)
{
	m_IsPlayingAttack = false;
}

/// <summary>
/// 防御終了関数
/// </summary>
/// <param name="_Mesh"></param>
void UPlayerAnimationManager::EndDefenceAnim(
	USkeletalMeshComponent* _Mesh
)
{
	UAnimInstance* l_AnimIns = General(_Mesh, m_GuardMontage);

	m_IsPlayingDefence = false;

	//ガードアニメーション停止
	l_AnimIns->Montage_Stop(Constant::m_ANIM_STOP_POINT, m_GuardMontage);
}

/// <summary>
/// 共通関数
/// </summary>
/// <returns></returns>
UAnimInstance* UPlayerAnimationManager::General(USkeletalMeshComponent* _Mesh,
	UAnimMontage* _Montage)
{
	if (!_Mesh || !_Montage)
		return nullptr;

	UAnimInstance* l_AnimIns = _Mesh->GetAnimInstance();

	if (!l_AnimIns)
		return nullptr;

	return l_AnimIns;
}