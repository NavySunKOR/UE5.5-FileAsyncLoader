// Fill out your copyright notice in the Description page of Project Settings.


#include "ImageTriggerActor.h"
#include "AssetManagingSubsystem.h"

// Sets default values
AImageTriggerActor::AImageTriggerActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AImageTriggerActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AImageTriggerActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AImageTriggerActor::CIE_LoadAssetsAsync()
{
	GetWorld()->GetSubsystem<UAssetManagingSubsystem>()->LoadImagesAsync();
}

void AImageTriggerActor::CIE_LoadAssets()
{
	GetWorld()->GetSubsystem<UAssetManagingSubsystem>()->LoadImagesSync();
}

