// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FSimpleScrrenLoadingModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

	SIMPLESCRRENLOADING_API void SetupScreenLoading();
private:
	void BeginLoadingScreen(const FString &MapName);
	void EndLoadingScreen(UWorld* World);
};
