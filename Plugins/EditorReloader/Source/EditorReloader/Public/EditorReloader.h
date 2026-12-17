// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FToolBarBuilder;
class FMenuBuilder;
class UToolMenu;

class FEditorReloaderModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
	
	/** This function will be bound to Command. */
	void PluginButtonClicked();
	void SaveBeforeExitClicked();

	bool IsSaveBeforeExitChecked() const;
	bool bSaveBeforeExit = true;
	
	
private:

	void RegisterMenus();
	void GenerateDropdownMenu(UToolMenu* Menu);



private:
	TSharedPtr<class FUICommandList> PluginCommands;
};
