// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/RestSpawner.h"

// Sets default values
ARestSpawner::ARestSpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	m_SpawnLoc = FVector::ZeroVector;

}

// Called when the game starts or when spawned
void ARestSpawner::BeginPlay()
{
	Super::BeginPlay();
	
}

/// <summary>
/// ãxåeèäê∂ê¨ä÷êî
/// </summary>
void ARestSpawner::SpawnRest()
{
    UE_LOG(LogTemp, Warning, TEXT("SpawnRest Called"));

    if (!m_RestClass)
    {
        UE_LOG(LogTemp, Error, TEXT("RestClass is NULL"));
        return;
    }

    if (m_RestActor)
    {
        UE_LOG(LogTemp, Warning, TEXT("RestActor Already Exists"));
        return;
    }

    FActorSpawnParameters l_SpawnParams;

    m_RestActor = GetWorld()->SpawnActor<ARestActor>(
        m_RestClass,
        GetActorLocation() + m_SpawnLoc,
        GetActorRotation(),
        l_SpawnParams
    );

    if (!m_RestActor)
    {
        UE_LOG(LogTemp, Error, TEXT("RestActor Spawn Failed"));
        return;
    }

    UE_LOG(LogTemp, Warning, TEXT("RestActor Spawn Success"));
}

/// <summary>
/// ãxåeèäîjä¸ä÷êî
/// </summary>
void ARestSpawner::DestroyRest()
{
    if (!m_RestActor)
        return;

    m_RestActor->Destroy();
    m_RestActor = nullptr;
}
