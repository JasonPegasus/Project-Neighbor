#include "SHyperConsole.h"
#include "EditorStyleSet.h"
#include "Styling/CoreStyle.h"
#include "Framework/MultiBox/MultiBoxBuilder.h"
#include "HAL/PlatformApplicationMisc.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SCheckBox.h"
#include "Widgets/Input/SComboButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Views/STableRow.h"

#define LOCTEXT_NAMESPACE "SHyperConsole"

void SHyperConsole::Construct(const FArguments& InArgs)
{
	Log = InArgs._Log;
	check(Log.IsValid());

	Log->OnEntryAdded.AddSP(this, &SHyperConsole::HandleEntryAdded);
	Log->OnRebuild.AddSP(this, &SHyperConsole::HandleRebuild);

	ChildSlot
	[
		SNew(SVerticalBox)

		+ SVerticalBox::Slot()
		.AutoHeight()
		.Padding(4.f)
		[
			SNew(SHorizontalBox)

			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Center)
			[
				SNew(SButton)
				.Text(LOCTEXT("Clear", "Clear"))
				.OnClicked_Lambda([this]()
				{
					Log->Clear();
					return FReply::Handled();
				})
			]

			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Center)
			.Padding(12.f, 0.f)
			[
				SNew(SCheckBox)
				.IsChecked_Lambda([this]()
				{
					return Log->GetClearOnPlay() ? ECheckBoxState::Checked : ECheckBoxState::Unchecked;
				})
				.OnCheckStateChanged_Lambda([this](ECheckBoxState State)
				{
					Log->SetClearOnPlay(State == ECheckBoxState::Checked);
				})
				[
					SNew(STextBlock).Text(LOCTEXT("ClearOnPlay", "Clear on Play"))
				]
			]

			+ SHorizontalBox::Slot()
			.FillWidth(1.f)

			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Center)
			[
				SNew(SComboButton)
				.OnGetMenuContent(this, &SHyperConsole::BuildFilterMenu)
				.ButtonContent()
				[
					SNew(STextBlock).Text(LOCTEXT("Filters", "Filters"))
				]
			]
		]

		+ SVerticalBox::Slot()
		.FillHeight(1.f)
		.Padding(4.f, 0.f, 4.f, 4.f)
		[
			SNew(SBorder)
			.BorderImage(FEditorStyle::GetBrush("ToolPanel.GroupBorder"))
			.Padding(2.f)
			[
				SAssignNew(ListView, SListView<FHyperConsoleEntryPtr>)
				.ListItemsSource(&FilteredEntries)
				.SelectionMode(ESelectionMode::Multi)
				.OnGenerateRow(this, &SHyperConsole::GenerateRow)
			]
		]
	];

	HandleRebuild();
}

TSharedRef<ITableRow> SHyperConsole::GenerateRow(FHyperConsoleEntryPtr Entry, const TSharedRef<STableViewBase>& OwnerTable)
{
	return SNew(STableRow<FHyperConsoleEntryPtr>, OwnerTable)
		[
			SNew(STextBlock)
			.Text(Entry->DisplayText)
			.ColorAndOpacity(FSlateColor(Entry->Color))
			.Font(FCoreStyle::GetDefaultFontStyle("Mono", 9))
		];
}

TSharedRef<SWidget> SHyperConsole::BuildFilterMenu()
{
	// false = el menu no se cierra al tildar, asi podes cambiar varios de una
	FMenuBuilder MenuBuilder(false, nullptr);
	TSharedPtr<FHyperConsoleLog> LogRef = Log;

	MenuBuilder.AddMenuEntry(
		LOCTEXT("All", "Select all"), FText::GetEmpty(), FSlateIcon(),
		FUIAction(FExecuteAction::CreateLambda([LogRef]() { LogRef->SetAllTypesEnabled(true); })));

	MenuBuilder.AddMenuEntry(
		LOCTEXT("None", "Select none"), FText::GetEmpty(), FSlateIcon(),
		FUIAction(FExecuteAction::CreateLambda([LogRef]() { LogRef->SetAllTypesEnabled(false); })));

	MenuBuilder.AddMenuSeparator();

	const UEnum* Enum = StaticEnum<EHyperPrintType>();
	for (int32 i = 0; i < Enum->NumEnums() - 1; ++i)
	{
		const EHyperPrintType Type = static_cast<EHyperPrintType>(Enum->GetValueByIndex(i));
		MenuBuilder.AddMenuEntry(
			Enum->GetDisplayNameTextByIndex(i), FText::GetEmpty(), FSlateIcon(),
			FUIAction(
				FExecuteAction::CreateLambda([LogRef, Type]() { LogRef->ToggleType(Type); }),
				FCanExecuteAction(),
				FIsActionChecked::CreateLambda([LogRef, Type]() { return LogRef->IsTypeEnabled(Type); })),
			NAME_None,
			EUserInterfaceActionType::ToggleButton);
	}

	return MenuBuilder.MakeWidget();
}

void SHyperConsole::HandleEntryAdded(const FHyperConsoleEntryPtr& Entry)
{
	if (!Log->IsTypeEnabled(Entry->Type))
	{ return; }

	// Solo se sigue el final si el usuario ya estaba abajo de todo
	if (!bScrollPending && (FilteredEntries.Num() == 0 || ListView->IsItemVisible(FilteredEntries.Last())))
	{
		bScrollPending = true;
	}

	FilteredEntries.Add(Entry);
	ListView->RequestListRefresh();
}

void SHyperConsole::HandleRebuild()
{
	FilteredEntries.Reset();
	for (const FHyperConsoleEntryPtr& Entry : Log->GetEntries())
	{
		if (Log->IsTypeEnabled(Entry->Type))
		{
			FilteredEntries.Add(Entry);
		}
	}

	ListView->ClearSelection();
	ListView->RequestListRefresh();
	bScrollPending = true;
}

void SHyperConsole::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
{
	SCompoundWidget::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);

	if (bScrollPending)
	{
		ListView->ScrollToBottom();
		bScrollPending = false;
	}
}

FReply SHyperConsole::OnKeyDown(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.IsControlDown() && InKeyEvent.GetKey() == EKeys::C)
	{
		TArray<FString> Lines;
		for (const FHyperConsoleEntryPtr& Entry : FilteredEntries)
		{
			if (ListView->IsItemSelected(Entry))
			{
				Lines.Add(Entry->DisplayText.ToString());
			}
		}

		if (Lines.Num() > 0)
		{
			FPlatformApplicationMisc::ClipboardCopy(*FString::Join(Lines, LINE_TERMINATOR));
			return FReply::Handled();
		}
	}

	return SCompoundWidget::OnKeyDown(MyGeometry, InKeyEvent);
}

#undef LOCTEXT_NAMESPACE
