// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RestActor.generated.h"

UCLASS()
class GAMBLING_HERO_API ARestActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARestActor();

protected:
    UPROPERTY(VisibleAnywhere,Category = "Rest")
	TObjectPtr<USceneComponent> m_Root;
};
