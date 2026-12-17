// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Framework/Commands/Commands.h"
#include "EditorReloaderStyle.h"

class FEditorReloaderCommands : public TCommands<FEditorReloaderCommands>
{
public:

	FEditorReloaderCommands()
		: TCommands<FEditorReloaderCommands>(TEXT("EditorReloader"), NSLOCTEXT("Contexts", "EditorReloader", "EditorReloader Plugin"), NAME_None, FEditorReloaderStyle::GetStyleSetName())
	{
	}

	// TCommands<> interface
	virtual void RegisterCommands() override;

public:
	TSharedPtr< FUICommandInfo > ExecuteReload;
	TSharedPtr< FUICommandInfo > SetSaveBeforeExit;
};
