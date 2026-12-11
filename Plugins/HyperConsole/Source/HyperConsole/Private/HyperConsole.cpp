// Copyright Epic Games, Inc. All Rights Reserved.

#include "HyperConsole.h"
#include "HyperConsoleStyle.h"
#include "HyperConsoleCommands.h"
#include "LevelEditor.h"
#include "Widgets/Docking/SDockTab.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Text/STextBlock.h"
#include "ToolMenus.h"

static const FName HyperConsoleTabName("HyperConsole");

#define LOCTEXT_NAMESPACE "FHyperConsoleModule"

void FHyperConsoleModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	
	FHyperConsoleStyle::Initialize();
	FHyperConsoleStyle::ReloadTextures();

	FHyperConsoleCommands::Register();
	
	PluginCommands = MakeShareable(new FUICommandList);

	PluginCommands->MapAction(
		FHyperConsoleCommands::Get().OpenPluginWindow,
		FExecuteAction::CreateRaw(this, &FHyperConsoleModule::PluginButtonClicked),
		FCanExecuteAction());

	UToolMenus::RegisterStartupCallback(FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FHyperConsoleModule::RegisterMenus));
	
	FGlobalTabmanager::Get()->RegisterNomadTabSpawner(HyperConsoleTabName, FOnSpawnTab::CreateRaw(this, &FHyperConsoleModule::OnSpawnPluginTab))
		.SetDisplayName(LOCTEXT("FHyperConsoleTabTitle", "HyperConsole"))
		.SetMenuType(ETabSpawnerMenuType::Hidden);
}

void FHyperConsoleModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.

	UToolMenus::UnRegisterStartupCallback(this);

	UToolMenus::UnregisterOwner(this);

	FHyperConsoleStyle::Shutdown();

	FHyperConsoleCommands::Unregister();

	FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(HyperConsoleTabName);
}

TSharedRef<SDockTab> FHyperConsoleModule::OnSpawnPluginTab(const FSpawnTabArgs& SpawnTabArgs)
{
	FText WidgetText = FText::Format(
		LOCTEXT("WindowWidgetText", "Add code to {0} in {1} to override this window's contents"),
		FText::FromString(TEXT("FHyperConsoleModule::OnSpawnPluginTab")),
		FText::FromString(TEXT("HyperConsole.cpp"))
		);

	return SNew(SDockTab)
		.TabRole(ETabRole::NomadTab)
		[
			// Put your tab content here!
			SNew(SVerticalBox)
			+ SVerticalBox::Slot()[
				SNew(SBox).HAlign(HAlign_Center).VAlign(VAlign_Top)
				[
					SNew(STextBlock).Text(WidgetText)
				]
			]
		];
}

void FHyperConsoleModule::PluginButtonClicked()
{
	FGlobalTabmanager::Get()->TryInvokeTab(HyperConsoleTabName);
}

void FHyperConsoleModule::RegisterMenus()
{
	// Owner will be used for cleanup in call to UToolMenus::UnregisterOwner
	FToolMenuOwnerScoped OwnerScoped(this);

	{
		UToolMenu* Menu = UToolMenus::Get()->ExtendMenu("LevelEditor.MainMenu.Window");
		{
			FToolMenuSection& Section = Menu->FindOrAddSection("WindowLayout");
			Section.AddMenuEntryWithCommandList(FHyperConsoleCommands::Get().OpenPluginWindow, PluginCommands);
		}
	}

	{
		UToolMenu* ToolbarMenu = UToolMenus::Get()->ExtendMenu("LevelEditor.LevelEditorToolBar");
		{
			FToolMenuSection& Section = ToolbarMenu->FindOrAddSection("Settings");
			{
				FToolMenuEntry& Entry = Section.AddEntry(FToolMenuEntry::InitToolBarButton(FHyperConsoleCommands::Get().OpenPluginWindow));
				Entry.SetCommandList(PluginCommands);
			}
		}
	}
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FHyperConsoleModule, HyperConsole)