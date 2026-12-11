// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Framework/Commands/Commands.h"
#include "HyperConsoleStyle.h"

class FHyperConsoleCommands : public TCommands<FHyperConsoleCommands>
{
public:

	FHyperConsoleCommands()
		: TCommands<FHyperConsoleCommands>(TEXT("HyperConsole"), NSLOCTEXT("Contexts", "HyperConsole", "HyperConsole Plugin"), NAME_None, FHyperConsoleStyle::GetStyleSetName())
	{
	}

	// TCommands<> interface
	virtual void RegisterCommands() override;

public:
	TSharedPtr< FUICommandInfo > OpenPluginWindow;
};