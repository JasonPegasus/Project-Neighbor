#include "HyperConsole.h"
#include "HyperConsoleStyle.h"
#include "HyperConsoleCommands.h"
#include "HyperConsoleLog.h"
#include "SHyperConsole.h"
#include "Widgets/Docking/SDockTab.h"
#include "ToolMenus.h"

static const FName HyperConsoleTabName("HyperConsole");

#define LOCTEXT_NAMESPACE "FHyperConsoleModule"

void FHyperConsoleModule::StartupModule()
{
	FHyperConsoleStyle::Initialize();
	FHyperConsoleStyle::ReloadTextures();

	ConsoleLog = MakeShared<FHyperConsoleLog>();
	ConsoleLog->Initialize();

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
	if (ConsoleLog.IsValid())
	{
		ConsoleLog->Shutdown();
		ConsoleLog.Reset();
	}

	UToolMenus::UnRegisterStartupCallback(this);

	UToolMenus::UnregisterOwner(this);

	FHyperConsoleStyle::Shutdown();

	FHyperConsoleCommands::Unregister();

	FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(HyperConsoleTabName);
}

TSharedRef<SDockTab> FHyperConsoleModule::OnSpawnPluginTab(const FSpawnTabArgs& SpawnTabArgs)
{
	return SNew(SDockTab)
		.TabRole(ETabRole::NomadTab)
		[
			SNew(SHyperConsole).Log(ConsoleLog)
		];
}

void FHyperConsoleModule::PluginButtonClicked()
{
	FGlobalTabmanager::Get()->TryInvokeTab(HyperConsoleTabName);
}

void FHyperConsoleModule::RegisterMenus()
{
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