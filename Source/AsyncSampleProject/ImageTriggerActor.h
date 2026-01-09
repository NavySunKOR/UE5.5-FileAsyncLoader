// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ImageTriggerActor.generated.h"

UCLASS()
class ASYNCSAMPLEPROJECT_API AImageTriggerActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AImageTriggerActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION(CallInEditor)
	void CIE_LoadAssetsAsync();

	UFUNCTION(CallInEditor)
	void CIE_LoadAssets();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	UPROPERTY(EditAnywhere)
	TArray<TSoftObjectPtr<UObject>> ObjectsToLoad;

};
