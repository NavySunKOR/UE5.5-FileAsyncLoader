// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "PerformanceLibrary.h"
#include "AssetManagingSubsystem.generated.h"

/**
 * 
 */

DECLARE_DELEGATE(FOnFileLoadCompleted);

class FFileAsyncLoader : public FRunnable
{
public:
	FFileAsyncLoader();
	~FFileAsyncLoader();

	virtual bool Init() override;
	virtual uint32 Run() override;
	virtual void Stop() override;
	virtual void Exit() override;

	const TArray<uint8*> GetFiles() const;
	FOnFileLoadCompleted OnAllFileLoaded;

protected:
	void OnFileLoaded();
protected:
	FRunnableThread* Thread;
	FString Dir;
	TArray<FString> ToLoadFileList;
	TArray<TArray<uint8>> LoadedFiles;
	int32 Index = 0;
	bool bIsRunning;
};

class ImageLoader
{
public:
	static TArray<FString> GetImageFiles(FString InDirectory);
	static void LoadImages(const FString& InDir, const TArray<FString>& InFileList, TArray<TArray<uint8>>& OutFiles, FOnFileLoadCompleted& InCompleteDelegate);
	static void LoadImage(const FString& InDir, const FString InFileName, TArray<uint8>& OutFile, FOnFileLoadCompleted& InCompleteDelegate);
};

UCLASS()
class ASYNCSAMPLEPROJECT_API UAssetManagingSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
public:	
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

public:
	void LoadAssetsAsync(TArray<TSoftObjectPtr<UObject>> InObjectsToLoad);
	void LoadAssetsSync(TArray<TSoftObjectPtr<UObject>> InObjectsToLoad);

	void LoadImagesSync();
	void LoadImagesAsync();

protected:
	void CheckOnLoadCompleted();
	void LoadAssetsAsyncCompleted();

protected:
	UPROPERTY(Transient)
	TArray<TObjectPtr<UObject>> Objects;

	UPROPERTY(Transient)
	TArray<TSoftObjectPtr<UObject>> TempAssets;

	TSharedPtr<FFileAsyncLoader> AsyncLoader;

	PerformanceTimer asyncTimer;
};
