// Copyright Epic Games, Inc. All Rights Reserved.

#include "HyperConsoleCommands.h"

#define LOCTEXT_NAMESPACE "FHyperConsoleModule"

void FHyperConsoleCommands::RegisterCommands()
{
	UI_COMMAND(OpenPluginWindow, "HyperConsole", "Bring up HyperConsole window", EUserInterfaceActionType::Button, FInputGesture());
}

#undef LOCTEXT_NAMESPACE
