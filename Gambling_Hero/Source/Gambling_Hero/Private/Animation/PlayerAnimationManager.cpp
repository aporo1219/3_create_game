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
    //アニメーションの可否
	if (!_Mesh || !m_AttackMontage)
		return;

	UAnimInstance* l_AnimIns = _Mesh->GetAnimInstance();

	if (!l_AnimIns)
		return;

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
	if (!_Mesh || !m_GuardMontage)
		return;

	UAnimInstance* l_AnimIns = _Mesh->GetAnimInstance();

	if (!l_AnimIns)
		return;

	l_AnimIns->Montage_Play(m_GuardMontage);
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
	if (!_Mesh || !m_GuardMontage)
		return;

	UAnimInstance* l_AnimIns = _Mesh->GetAnimInstance();

	if (!l_AnimIns)
		return;

	m_IsPlayingDefence = false;

	//ガードアニメーション停止
	l_AnimIns->Montage_Stop(0.2f, m_GuardMontage);
}