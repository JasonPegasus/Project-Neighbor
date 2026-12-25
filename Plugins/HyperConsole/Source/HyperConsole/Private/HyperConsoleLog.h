#pragma once

#include "CoreMinimal.h"
#include "HyperPrintType.h"

struct FHyperConsoleEntry
{
	FText DisplayText;
	FLinearColor Color;
	EHyperPrintType Type;
};

typedef TSharedPtr<FHyperConsoleEntry> FHyperConsoleEntryPtr;

/**
 * Guarda los mensajes y el estado de la consola.
 * Vive lo que vive el modulo, asi no se pierden prints con la ventana cerrada.
 */
class FHyperConsoleLog : public TSharedFromThis<FHyperConsoleLog>
{
public:
	void Initialize();
	void Shutdown();

	const TArray<FHyperConsoleEntryPtr>& GetEntries() const { return Entries; }

	void Clear(const bool clearFilter = false, EHyperPrintType Type = EHyperPrintType::Other);

	bool IsTypeEnabled(EHyperPrintType Type) const { return !DisabledTypes.Contains(static_cast<uint8>(Type)); }
	void ToggleType(EHyperPrintType Type);
	void SetAllTypesEnabled(bool bEnabled);

	bool GetClearOnPlay() const { return bClearOnPlay; }
	void SetClearOnPlay(bool bValue);

	/** Entro un mensaje nuevo (sin filtrar). */
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnEntryAdded, const FHyperConsoleEntryPtr&);
	FOnEntryAdded OnEntryAdded;

	/** Hay que reconstruir la lista visible (clear, cambio de filtro, recorte). */
	DECLARE_MULTICAST_DELEGATE(FOnRebuild);
	FOnRebuild OnRebuild;

private:
	void HandlePrint(const FText& Text, FLinearColor Color, EHyperPrintType Type);
	void HandlePreBeginPIE(bool bIsSimulating);
	void LoadSettings();
	void SaveSettings() const;

	TArray<FHyperConsoleEntryPtr> Entries;
	TSet<uint8> DisabledTypes;
	bool bClearOnPlay = true;

	FDelegateHandle PrintHandle;
	FDelegateHandle ClearHandle;
	FDelegateHandle PIEHandle;

	static const int32 MaxEntries = 20000;
};
