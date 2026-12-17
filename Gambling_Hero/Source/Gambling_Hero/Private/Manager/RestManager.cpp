// Fill out your copyright notice in the Description page of Project Settings.


#include "Manager/RestManager.h"
#include "Actor/RestSpawner.h"
#include "Controller/GamePlayerController.h"

// Sets default values for this component's properties
URestManager::URestManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void URestManager::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

/// <summary>
/// ‹xŒeŠJnŠÖ”
/// </summary>
/// <param name="_Player"></param>
void URestManager::StartRest(APlayerActor* _Player,
	AGamePlayerController* _Controller,
	ARestSpawner* _Spawner)
{
	if (!_Player || !_Controller || !_Spawner)
		return;

	m_Player = _Player;
	m_PlayerController = _Controller;
	m_RestSpawner = _Spawner;

	//‹xŒeŠ¶¬
	m_RestSpawner->SpawnRest();
}

/// <summary>
/// •ñVó‚¯æ‚éŠÖ”
/// </summary>
void URestManager::GetReward()
{
	if (!CheckPlayer())
		return;

	//‚¨‹àæ“¾
	m_Player->ChangeMoney(m_REWARD_COIN);

	//HP‰ñ•œ
	m_Player->HealHP(m_REWARD_HP);

	//‹xŒeI—¹
	EndRest();
}

/// <summary>
/// ‹xŒeI‚í‚è
/// </summary>
void URestManager::EndRest()
{
	//‹xŒeŠ”jŠü
	if (m_RestSpawner)
	{
		m_RestSpawner->DestroyRest();
	}

	if (m_PlayerController)
	{
		m_PlayerController->CloseRestUI();
	}

	m_Player = nullptr;
	m_PlayerController = nullptr;
	m_RestSpawner = nullptr;
}

/// <summary>
/// ƒvƒŒƒCƒ„[ƒ`ƒFƒbƒNŠÖ”
/// </summary>
bool URestManager::CheckPlayer()
{
	if (!m_Player)
		return false;

	return true;
}