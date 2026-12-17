// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Actor/RestActor.h"
#include "RestSpawner.generated.h"

UCLASS()
class GAMBLING_HERO_API ARestSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARestSpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	//ê∂ê¨Ç∑ÇÈãxåeèÍÉNÉâÉX
	UPROPERTY(EditAnywhere,Category = "Rest")
	TSubclassOf<ARestActor> m_RestClass;

	//ê∂ê¨à íu
	UPROPERTY(EditAnywhere,Category = "Rest")
	FVector  m_SpawnLoc;

	//ê∂ê¨ÇµÇΩãxåeèÍ
	UPROPERTY()
	TObjectPtr<ARestActor> m_RestActor;

public:
	//ãxåeèäê∂ê¨
	void SpawnRest();

	//ãxåeèäîjä¸
	void DestroyRest();
};
