#include "HyperConsoleLog.h"
#include "HyperConsoleLibrary.h"
#include "Editor.h"
#include "Misc/ConfigCacheIni.h"

namespace
{
	const TCHAR* ConfigSection = TEXT("HyperConsole");
}

void FHyperConsoleLog::Initialize()
{
	LoadSettings();
	PrintHandle = UHyperConsoleLibrary::OnHyperPrint().AddSP(this, &FHyperConsoleLog::HandlePrint);
	ClearHandle = UHyperConsoleLibrary::OnHyperClear().AddSP(this, &FHyperConsoleLog::Clear);
	PIEHandle = FEditorDelegates::PreBeginPIE.AddSP(this, &FHyperConsoleLog::HandlePreBeginPIE);
}
void FHyperConsoleLog::Shutdown()
{
	UHyperConsoleLibrary::OnHyperPrint().Remove(PrintHandle);
	UHyperConsoleLibrary::OnHyperClear().Remove(ClearHandle);
	FEditorDelegates::PreBeginPIE.Remove(PIEHandle);
}

void FHyperConsoleLog::HandlePrint(const FText& Text, FLinearColor Color, EHyperPrintType Type)
{
	const UEnum* Enum = StaticEnum<EHyperPrintType>();
	const FString Line = FString::Printf(TEXT("[%s] [%s] %s"),
		*FDateTime::Now().ToString(TEXT("%H:%M:%S")),
		*Enum->GetDisplayNameTextByValue(static_cast<int64>(Type)).ToString(),
		*Text.ToString());

	FHyperConsoleEntryPtr Entry = MakeShared<FHyperConsoleEntry>();
	Entry->DisplayText = FText::FromString(Line);
	Entry->Color = Color;
	Entry->Type = Type;
	Entries.Add(Entry);

	if (Entries.Num() > MaxEntries)
	{
		// Se recorta de a bloques para no reconstruir la lista en cada print
		Entries.RemoveAt(0, MaxEntries / 10);
		OnRebuild.Broadcast();
	}
	else
	{
		OnEntryAdded.Broadcast(Entry);
	}
}

void FHyperConsoleLog::HandlePreBeginPIE(bool bIsSimulating)
{
	if (bClearOnPlay)
	{
		Clear();
	}
}

void FHyperConsoleLog::Clear(const bool clearFilter, const EHyperPrintType Type)
{
	if (clearFilter) 
	{
		Entries.RemoveAll([Type](const TSharedPtr<FHyperConsoleEntry>& entry){ return entry.IsValid() && entry->Type == Type; });
	}
	else { Entries.Empty(); }
	OnRebuild.Broadcast();
}

void FHyperConsoleLog::ToggleType(EHyperPrintType Type)
{
	const uint8 Value = static_cast<uint8>(Type);
	if (DisabledTypes.Remove(Value) == 0)
	{
		DisabledTypes.Add(Value);
	}
	SaveSettings();
	OnRebuild.Broadcast();
}

void FHyperConsoleLog::SetAllTypesEnabled(bool bEnabled)
{
	DisabledTypes.Empty();
	if (!bEnabled)
	{
		const UEnum* Enum = StaticEnum<EHyperPrintType>();
		for (int32 i = 0; i < Enum->NumEnums() - 1; ++i)
		{
			DisabledTypes.Add(static_cast<uint8>(Enum->GetValueByIndex(i)));
		}
	}
	SaveSettings();
	OnRebuild.Broadcast();
}

void FHyperConsoleLog::SetClearOnPlay(bool bValue)
{
	bClearOnPlay = bValue;
	SaveSettings();
}

void FHyperConsoleLog::LoadSettings()
{
	GConfig->GetBool(ConfigSection, TEXT("ClearOnPlay"), bClearOnPlay, GEditorPerProjectIni);

	// Se guardan por nombre, asi reordenar el enum no rompe los filtros
	TArray<FString> Names;
	GConfig->GetArray(ConfigSection, TEXT("DisabledTypes"), Names, GEditorPerProjectIni);

	const UEnum* Enum = StaticEnum<EHyperPrintType>();
	for (const FString& Name : Names)
	{
		for (int32 i = 0; i < Enum->NumEnums() - 1; ++i)
		{
			if (Enum->GetNameStringByIndex(i) == Name)
			{
				DisabledTypes.Add(static_cast<uint8>(Enum->GetValueByIndex(i)));
				break;
			}
		}
	}
}

void FHyperConsoleLog::SaveSettings() const
{
	TArray<FString> Names;
	const UEnum* Enum = StaticEnum<EHyperPrintType>();
	for (uint8 Value : DisabledTypes)
	{
		Names.Add(Enum->GetNameStringByValue(Value));
	}

	GConfig->SetBool(ConfigSection, TEXT("ClearOnPlay"), bClearOnPlay, GEditorPerProjectIni);
	GConfig->SetArray(ConfigSection, TEXT("DisabledTypes"), Names, GEditorPerProjectIni);
	GConfig->Flush(false, GEditorPerProjectIni);
}
