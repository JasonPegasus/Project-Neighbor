#include "HyperConsoleLibrary.h"
#include "Async/Async.h"

FOnHyperPrint& UHyperConsoleLibrary::OnHyperPrint()
{
	static FOnHyperPrint Delegate;
	return Delegate;
}

FOnHyperClear& UHyperConsoleLibrary::OnHyperClear()
{
	static FOnHyperClear Delegate;
	return Delegate;
}


void UHyperConsoleLibrary::HyperPrintString(const FString& Text, FLinearColor Color, EHyperPrintType Type)
{
#if WITH_EDITOR
	HyperPrint(FText::FromString(Text), Color, Type);
#endif
}


void UHyperConsoleLibrary::HyperPrint(const FText& Text, FLinearColor Color, EHyperPrintType Type)
{
#if WITH_EDITOR
	if (IsInGameThread())
	{
		OnHyperPrint().Broadcast(Text, Color, Type);
	}
	else
	{
		AsyncTask(ENamedThreads::GameThread, [Text, Color, Type]()
		{
			OnHyperPrint().Broadcast(Text, Color, Type);
		});
	}
#endif
}

void UHyperConsoleLibrary::HyperClear(bool clearFilter, EHyperPrintType Type)
{
	OnHyperClear().Broadcast(clearFilter, Type);
}