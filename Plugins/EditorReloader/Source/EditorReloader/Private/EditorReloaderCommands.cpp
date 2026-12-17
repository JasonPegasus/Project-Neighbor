// Copyright Epic Games, Inc. All Rights Reserved.

#include "EditorReloaderCommands.h"

#define LOCTEXT_NAMESPACE "FEditorReloaderModule"

void FEditorReloaderCommands::RegisterCommands()
{
	UI_COMMAND(ExecuteReload, "Reload Editor", "Closes and re-opens the editor", 
		EUserInterfaceActionType::Button, FInputChord(EKeys::R, EModifierKey::Control | EModifierKey::Alt));
	UI_COMMAND(SetSaveBeforeExit, "Save Before Exit", "If enabled, editor will save all changes before reloading",
		EUserInterfaceActionType::ToggleButton, FInputChord());
}

#undef LOCTEXT_NAMESPACE
