#pragma once

#include "CoreMinimal.h"
#include "HyperPrintType.generated.h"

/**
 * Categorias de Hyper Print.
 * Para agregar una nueva: sumala AL FINAL de la lista y recompila.
 * El dropdown de filtros de la consola la detecta solo.
 */
UENUM(BlueprintType)
enum class EHyperPrintType : uint8
{
	Other			UMETA(DisplayName = "Other"),
	AI_Vision		UMETA(DisplayName = "AI - Vision"),
	AI_Listening	UMETA(DisplayName = "AI - Listening"),
	AI_Intelligence	UMETA(DisplayName = "AI - Intelligence"),
};