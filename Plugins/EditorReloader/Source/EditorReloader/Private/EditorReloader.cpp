// Copyright Epic Games, Inc. All Rights Reserved.

#include "EditorReloader.h"
#include "EditorReloaderStyle.h"
#include "EditorReloaderCommands.h"
#include "Misc/MessageDialog.h"
#include "Misc/ConfigCacheIni.h"
#include "Editor.h"
#include "FileHelpers.h"
#include "UnrealEdMisc.h"
#include "LevelEditor.h"
#include "ToolMenus.h"

static const FName EditorReloaderTabName("EditorReloader");

#define LOCTEXT_NAMESPACE "FEditorReloaderModule"

void FEditorReloaderModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	
	FEditorReloaderStyle::Initialize();
	FEditorReloaderStyle::ReloadTextures();

	FEditorReloaderCommands::Register();
	
	PluginCommands = MakeShareable(new FUICommandList);

	GConfig->GetBool(TEXT("EditorReloader"), TEXT("bSaveBeforeExit"), bSaveBeforeExit, GEditorPerProjectIni);

	PluginCommands->MapAction(
		FEditorReloaderCommands::Get().ExecuteReload,
		FExecuteAction::CreateRaw(this, &FEditorReloaderModule::PluginButtonClicked),
		FCanExecuteAction());

	PluginCommands->MapAction(
		FEditorReloaderCommands::Get().SetSaveBeforeExit,
		FExecuteAction::CreateRaw(this, &FEditorReloaderModule::SaveBeforeExitClicked),
		FCanExecuteAction(),
		FIsActionChecked::CreateRaw(this, &FEditorReloaderModule::IsSaveBeforeExitChecked)
	);

	FLevelEditorModule& LevelEditorModule = FModuleManager::LoadModuleChecked<FLevelEditorModule>("LevelEditor");
	LevelEditorModule.GetGlobalLevelEditorActions()->Append(PluginCommands.ToSharedRef());

	UToolMenus::RegisterStartupCallback(FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FEditorReloaderModule::RegisterMenus));
}

void FEditorReloaderModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.

	UToolMenus::UnRegisterStartupCallback(this);

	UToolMenus::UnregisterOwner(this);

	FEditorReloaderStyle::Shutdown();

	FEditorReloaderCommands::Unregister();
}

void FEditorReloaderModule::SaveBeforeExitClicked() 
{
	bSaveBeforeExit = !bSaveBeforeExit;
	GConfig->SetBool(TEXT("EditorReloader"), TEXT("bSaveBeforeExit"), bSaveBeforeExit, GEditorPerProjectIni);
	GConfig->Flush(false, GEditorPerProjectIni);

	FText DialogText = FText::Format(
		LOCTEXT("PluginButtonDialogText", "enrique!"),
		FText::FromString(TEXT("FEditorReloaderModule::PluginButtonClicked()")),
		FText::FromString(TEXT("EditorReloader.cpp"))
	);
	FMessageDialog::Open(EAppMsgType::Ok, DialogText);
}

bool FEditorReloaderModule::IsSaveBeforeExitChecked() const { return bSaveBeforeExit; }

void FEditorReloaderModule::PluginButtonClicked()
{
	// 1. No hacer nada si estas en Play
	if (GEditor && GEditor->PlayWorld)
	{
		FMessageDialog::Open(EAppMsgType::Ok, LOCTEXT("StopPIEFirst", "Stop Playmode before Restarting"));
		return;
	}

	// 2. Guardar todo sin preguntar, si esta tildado
	if (bSaveBeforeExit)
	{
		const bool bSaved = FEditorFileUtils::SaveDirtyPackages(
			false, // bPromptUserToSave: no preguntar
			true,  // bSaveMapPackages: guardar mapas
			true   // bSaveContentPackages: guardar assets (blueprints, materiales...)
		);

		if (!bSaved)
		{
			FMessageDialog::Open(EAppMsgType::Ok, LOCTEXT("SaveFailed", "No se pudo guardar todo. Se cancela el reinicio."));
			return;
		}
	}

	// 3. Cerrar y volver a abrir este mismo proyecto
	FUnrealEdMisc::Get().RestartEditor(false); // false = sin preguntar "seguro que queres reiniciar?"
}

void FEditorReloaderModule::RegisterMenus()
{
	FToolMenuOwnerScoped OwnerScoped(this);

	{
		UToolMenu* Menu = UToolMenus::Get()->ExtendMenu("LevelEditor.MainMenu.Window");
		{
			FToolMenuSection& Section = Menu->FindOrAddSection("WindowLayout");
			Section.AddMenuEntryWithCommandList(FEditorReloaderCommands::Get().ExecuteReload, PluginCommands);
		}
	}

	{
		UToolMenu* ToolbarMenu = UToolMenus::Get()->ExtendMenu("LevelEditor.LevelEditorToolBar");
		FToolMenuSection& Section = ToolbarMenu->FindOrAddSection("Settings");

		// Boton principal
		FToolMenuEntry& Entry = Section.AddEntry(FToolMenuEntry::InitToolBarButton(FEditorReloaderCommands::Get().ExecuteReload));
		Entry.SetCommandList(PluginCommands);

		// Flechita del dropdown (tiene que ir justo despues del boton)
		Section.AddEntry(FToolMenuEntry::InitComboButton(
			"EditorReloaderOptions",
			FUIAction(),
			FNewToolMenuChoice(FNewToolMenuDelegate::CreateRaw(this, &FEditorReloaderModule::GenerateDropdownMenu)),
			LOCTEXT("ReloaderOptionsLabel", "Reload Options"),
			LOCTEXT("ReloaderOptionsTooltip", "EditorReloader options"),
			FSlateIcon(),
			true // bSimpleComboBox: solo la flecha
		));
	}
}

void FEditorReloaderModule::GenerateDropdownMenu(UToolMenu* Menu)
{
	FToolMenuSection& Section = Menu->AddSection("ReloadOptions", LOCTEXT("ReloadOptions", "Reload Options"));
	Section.AddMenuEntryWithCommandList(FEditorReloaderCommands::Get().SetSaveBeforeExit, PluginCommands);
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FEditorReloaderModule, EditorReloader)