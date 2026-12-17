#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/Views/SListView.h"
#include "HyperConsoleLog.h"

class SHyperConsole : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SHyperConsole) {}
		SLATE_ARGUMENT(TSharedPtr<FHyperConsoleLog>, Log)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override;
	virtual FReply OnKeyDown(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent) override;

private:
	TSharedRef<ITableRow> GenerateRow(FHyperConsoleEntryPtr Entry, const TSharedRef<STableViewBase>& OwnerTable);
	TSharedRef<SWidget> BuildFilterMenu();

	void HandleEntryAdded(const FHyperConsoleEntryPtr& Entry);
	void HandleRebuild();

	TSharedPtr<FHyperConsoleLog> Log;
	TArray<FHyperConsoleEntryPtr> FilteredEntries;
	TSharedPtr<SListView<FHyperConsoleEntryPtr>> ListView;
	bool bScrollPending = true;
};
