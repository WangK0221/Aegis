// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.

#include "SimpleScrrenLoading.h"
#include "SScrrenLoading.h"
#include "MoviePlayer.h"

#define LOCTEXT_NAMESPACE "FSimpleScrrenLoadingModule"

void FSimpleScrrenLoadingModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module

}

void FSimpleScrrenLoadingModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
}

void FSimpleScrrenLoadingModule::SetupScreenLoading()
{
	FCoreUObjectDelegates::PreLoadMap.AddRaw(this, &FSimpleScrrenLoadingModule::BeginLoadingScreen);
	FCoreUObjectDelegates::PostLoadMapWithWorld.AddRaw(this, &FSimpleScrrenLoadingModule::EndLoadingScreen);
}

void FSimpleScrrenLoadingModule::BeginLoadingScreen(const FString &MapName)
{
	FLoadingScreenAttributes LoadingScreenArg;
	LoadingScreenArg.bAutoCompleteWhenLoadingCompletes = false;
	LoadingScreenArg.bMoviesAreSkippable = true;
	LoadingScreenArg.bWaitForManualStop = false;
	LoadingScreenArg.PlaybackType = EMoviePlaybackType::MT_LoadingLoop;
	LoadingScreenArg.WidgetLoadingScreen = SNew(SScreenLoading, MapName);

	GetMoviePlayer()->SetupLoadingScreen(LoadingScreenArg);
	GetMoviePlayer()->PlayMovie();
}

void FSimpleScrrenLoadingModule::EndLoadingScreen(UWorld* World)
{

}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FSimpleScrrenLoadingModule, SimpleScrrenLoading)