// Fill out your copyright notice in the Description page of Project Settings.


#include "AssetManagingSubsystem.h"
#include "Engine/StreamableManager.h"
#include "Engine/AssetManager.h"
#include "HAL/FileManagerGeneric.h"

FFileAsyncLoader::FFileAsyncLoader()
{
	Thread = FRunnableThread::Create(this, TEXT("FFileAsyncLoaderThread"), 0, TPri_Normal);
}

FFileAsyncLoader::~FFileAsyncLoader()
{
}

bool FFileAsyncLoader::Init()
{
	bIsRunning = true;
	UE_LOG(LogTemp,Warning,TEXT("FFileAsyncLoader::Init"))
	return true;
}

uint32 FFileAsyncLoader::Run()
{
	UE_LOG(LogTemp, Warning, TEXT("FFileAsyncLoader::Run"))
	FString ImgPath = FPaths::ProjectDir() + "Images/";
	TArray<FString> ImageFileNames = ImageLoader::GetImageFiles(ImgPath);
	TArray<TArray<uint8>> ImageFiles;
	FOnFileLoadCompleted OnLoadedCompletes;
	ImageLoader::LoadImages(ImgPath, ImageFileNames, ImageFiles, OnLoadedCompletes);
	UE_LOG(LogTemp, Warning, TEXT("FFileAsyncLoader::RunEnd"))
	return 0;
}

void FFileAsyncLoader::Stop()
{
	UE_LOG(LogTemp, Warning, TEXT("FFileAsyncLoader::Stop"))
}

void FFileAsyncLoader::Exit()
{
	UE_LOG(LogTemp, Warning, TEXT("FFileAsyncLoader::Exit"))
	delete Thread;
	Thread = nullptr;
}

void FFileAsyncLoader::OnFileLoaded()
{
	++Index;
}

void UAssetManagingSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{

}

void UAssetManagingSubsystem::Deinitialize()
{
	for (int32 i = Objects.Num() - 1; i >= 0; --i)
	{
		Objects.RemoveAt(i);
	}
}

void UAssetManagingSubsystem::LoadAssetsAsync(TArray<TSoftObjectPtr<UObject>> InObjectsToLoad)
{
	UE_LOG(LogTemp, Warning, TEXT("Begin"));
	asyncTimer.StartTimer();
	TempAssets = InObjectsToLoad;
	TArray<FSoftObjectPath> ItemsToStream;
	FStreamableManager& Streamable = UAssetManager::GetStreamableManager();
	for (int32 i = 0; i < InObjectsToLoad.Num(); ++i)
	{
		ItemsToStream.AddUnique(InObjectsToLoad[i].ToSoftObjectPath());
	}
	Streamable.RequestAsyncLoad(ItemsToStream, FStreamableDelegate::CreateUObject(this, &UAssetManagingSubsystem::LoadAssetsAsyncCompleted));
	UE_LOG(LogTemp, Warning, TEXT("Done"));
}

void UAssetManagingSubsystem::LoadAssetsSync(TArray<TSoftObjectPtr<UObject>> InObjectsToLoad)
{
	UE_LOG(LogTemp, Warning, TEXT("Begin"));
	PerformanceTimer timer(true);
	for (TSoftObjectPtr<UObject>& Object : InObjectsToLoad)
	{
		Objects.Add(Object.LoadSynchronous());
	}
	timer.EndTimer();
	UE_LOG(LogTemp, Warning, TEXT("Done"));
}

void UAssetManagingSubsystem::LoadImagesSync()
{
	UE_LOG(LogTemp, Warning, TEXT("Begin"));
	PerformanceTimer timer(true);
	FString ImgPath = FPaths::ProjectDir() + "Images/";
	TArray<FString> ImageFileNames = ImageLoader::GetImageFiles(ImgPath);
	TArray<TArray<uint8>> ImageFiles;
	FOnFileLoadCompleted OnLoadedCompletes;
	OnLoadedCompletes.BindUObject(this, &UAssetManagingSubsystem::CheckOnLoadCompleted);
	ImageLoader::LoadImages(ImgPath, ImageFileNames, ImageFiles, OnLoadedCompletes);
	UE_LOG(LogTemp, Warning, TEXT("Done"));

}

void UAssetManagingSubsystem::LoadImagesAsync()
{
	const FString ImgPath = FPaths::GetProjectFilePath() + "Images/";

	AsyncLoader = MakeShared<FFileAsyncLoader>();
	AsyncLoader->OnAllFileLoaded.BindUObject(this, &UAssetManagingSubsystem::CheckOnLoadCompleted);
}

void UAssetManagingSubsystem::CheckOnLoadCompleted()
{
	if (AsyncLoader)
	{
		AsyncLoader.Reset();
	}

	UE_LOG(LogTemp,Warning,TEXT("UAssetManagingSubsystem::CheckOnLoadComplete"))
}

void UAssetManagingSubsystem::LoadAssetsAsyncCompleted()
{
	for (TSoftObjectPtr<UObject>& Loaded : TempAssets)
	{
		Objects.Add(Loaded.Get());
	}
	asyncTimer.EndTimer();
}

void ImageLoader::LoadImages(const FString& InDir,const TArray<FString>& InFileList, TArray<TArray<uint8>>& OutFiles, FOnFileLoadCompleted& InCompleteDelegate)
{
	for (const FString& FileNames : InFileList)
	{
		TArray<uint8> File;
		const FString FileToLoad = *(InDir + FileNames);
		FFileHelper::LoadFileToArray(File, *FileToLoad);
		OutFiles.Add(File);
	}

	InCompleteDelegate.ExecuteIfBound();
}

void ImageLoader::LoadImage(const FString& InDir, const FString InFileName, TArray<uint8>& OutFile, FOnFileLoadCompleted& InCompleteDelegate)
{
	const FString FileToLoad = *(InDir + InFileName);
	FFileHelper::LoadFileToArray(OutFile, *FileToLoad);

	InCompleteDelegate.ExecuteIfBound();
}

TArray<FString> ImageLoader::GetImageFiles(FString InDirectory)
{
	TArray<FString> Files;
	IFileManager::Get().FindFiles(Files, *InDirectory, TEXT(".png"));
	UE_LOG(LogTemp,Warning,TEXT("Files.Num() : %d"),Files.Num())
	return Files;
}