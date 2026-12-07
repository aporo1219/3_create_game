// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/EnemySpawer.h"

// Sets default values
AEnemySpawer::AEnemySpawer()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	//‰ŠúˆÊ’u
	m_SpawnLoc = FVector::ZeroVector;
}

// Called when the game starts or when spawned
void AEnemySpawer::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AEnemySpawer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

/// <summary>
///	“G¶¬ŠÖ”
/// </summary>
/// <returns></returns>
AEnemyActor* AEnemySpawer::Spawn(FVector _SpawnLoc)
{
	//“GƒNƒ‰ƒX‚ª‚È‚¢ê‡
	if (!m_EnemyClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("No_EnemyClass"));
		return nullptr;
	}

	//“G‚Ì¶¬
	AEnemyActor* l_Enemy =
		GetWorld()->SpawnActor<AEnemyActor>(
			m_EnemyClass,
			_SpawnLoc,
			GetActorRotation()
		);

	//¶¬‚Å‚«‚È‚¢ê‡
	if(!l_Enemy)
	{
		UE_LOG(LogTemp, Warning, TEXT("CreateEnemy_Failed"));
		return nullptr;
	}

	//“Gƒf[ƒ^İ’è
	l_Enemy->SetData(m_EnemyData);

	return l_Enemy;
}

/// <summary>
/// •¡”‚Ì“G‚ğ¶¬
/// </summary>
/// <param name="_EnemuNum"></param>
/// <returns></returns>
TArray<AEnemyActor*> AEnemySpawer::SpawnEnemies(int32 _EnemyNum)
{
	TArray<AEnemyActor*> l_Enemies;

	//“G‚Ì”‚ª0ˆÈ‰º‚È‚ç‚Î¶¬‚µ‚È‚¢
	if (_EnemyNum <= 0)
		return l_Enemies;

	//¶¬
	for (int32 i = 0; i < _EnemyNum; i++)
	{
		//’†‰›‚ğŠî€‚Å•À‚×‚é
		float l_Offset =
			(i - (_EnemyNum - Constant::m_CORRECTION_NUM) * Constant::m_CORRECTION_POS) *
			Constant::m_SPACE_POS;

		FVector l_Loc =
			m_SpawnLoc + GetActorForwardVector() * l_Offset;

		AEnemyActor* l_Enemy = Spawn(l_Loc);

		if (l_Enemy)
		{
			l_Enemies.Add(l_Enemy);
		}
	}

	return l_Enemies;
}
