// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Other/Constant.h"
#include "PlayerAnimationManager.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class GAMBLING_HERO_API UPlayerAnimationManager : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPlayerAnimationManager();

protected:
	//攻撃アニメーション
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category = "Animation")
	TObjectPtr<UAnimMontage> m_AttackMontage;
	//防御アニメーション
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category = "Animation")
	TObjectPtr<UAnimMontage> m_GuardMontage;
	//死亡アニメーション
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> m_DeathMontage;
private:
	//攻撃モーション再生中フラグ
	bool m_IsPlayingAttack{ false };
	//防御モーション再生フラグ
	bool m_IsPlayingDefence{ false };
	//死亡モーション再生フラグ
	bool m_IsPlayingDeath{ false };
public:	
	//攻撃アニメーション再生
	void PlayAttackAnim(USkeletalMeshComponent* _Mesh);
	//防御アニメーション再生
	void PlayDefenceAnim(USkeletalMeshComponent* _Mesh);
	//死亡アニメーション再生
	void PlayDeathAnim(USkeletalMeshComponent* _Mesh);
	//攻撃モーション終了
	void OnAttackAnimEnd(UAnimMontage* _Montage,
		bool _Interrupted);
	//防御終了
	void EndDefenceAnim(USkeletalMeshComponent* _Mesh);
	//死亡終了
	void EndDeathAnim(USkeletalMeshComponent* _Mesh);

	//共通関数
	UAnimInstance* General(USkeletalMeshComponent* _Mesh,
		UAnimMontage* _Montage);

	bool GetIsPlayingAttack() const { return m_IsPlayingAttack; }
};
