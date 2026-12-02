// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "Sound/SoundBase.h"
#include "SmartPhysicalMaterial.generated.h"

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class PROJECTNEIGHBOR_A2_API USmartPhysicalMaterial : public UPhysicalMaterial
{
	GENERATED_BODY()
public:

	UPROPERTY()
	USoundBase* StoredEvent;
};
