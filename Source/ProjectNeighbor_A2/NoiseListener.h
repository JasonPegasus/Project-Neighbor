// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "NoiseSubsystem.h"
#include "NoiseListener.generated.h"

USTRUCT(BlueprintType)
struct FHeardNoise
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly) FNoise Noise;
	UPROPERTY(BlueprintReadOnly) float Distance = 0.f;
	UPROPERTY(BlueprintReadOnly) float Importance = 0.f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnListenerTick, const TArray<FHeardNoise>&, HeardNoises);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTNEIGHBOR_A2_API UNoiseListener : public USceneComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UNoiseListener();
	UPROPERTY(BlueprintAssignable) FOnListenerTick OnListenerTick;
	UPROPERTY(EditAnywhere) TMap<ENoiseType, float> TypeImportanceMultipliers = {
		{ ENoiseType::Other, 1.0f },
		{ ENoiseType::ItemHit, 1.0f },
		{ ENoiseType::Breaking, 2.0f },
		{ ENoiseType::Footstep, 0.5f },
		{ ENoiseType::Action, 1.0f },
	};
	UPROPERTY() UNoiseSubsystem* noiseSys = nullptr;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
