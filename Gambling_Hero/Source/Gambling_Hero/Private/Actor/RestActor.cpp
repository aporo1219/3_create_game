// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/RestActor.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ARestActor::ARestActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	//RootComponent
	m_Root = CreateDefaultSubobject<USceneComponent>(
		TEXT("Root")
	);

	SetRootComponent(m_Root);
}
