#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "HyperPrintType.h"
#include "HyperConsoleLibrary.generated.h"

DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnHyperPrint, const FText& /*Text*/, FLinearColor /*Color*/, EHyperPrintType /*Type*/);

UCLASS()
class HYPERCONSOLERUNTIME_API UHyperConsoleLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Imprime un mensaje en la ventana HyperConsole. Tambien se puede llamar desde C++. */
	UFUNCTION(BlueprintCallable, Category = "HyperConsole",
		meta = (DisplayName = "Hyper Print Text", AutoCreateRefTerm = "Text", DevelopmentOnly, Keywords = "log print console debug"))
	static void HyperPrint(const FText& Text, FLinearColor Color = FLinearColor::White, EHyperPrintType Type = EHyperPrintType::Other);
	UFUNCTION(BlueprintCallable, Category = "HyperConsole",
		meta = (DisplayName = "Hyper Print String", AutoCreateRefTerm = "Text", DevelopmentOnly, Keywords = "log print console debug"))
	static void HyperPrintString(const FString& Text, FLinearColor Color = FLinearColor::White, EHyperPrintType Type = EHyperPrintType::Other);

	/** La ventana (modulo de editor) se suscribe aca. Se dispara siempre en el game thread. */
	static FOnHyperPrint& OnHyperPrint();
};