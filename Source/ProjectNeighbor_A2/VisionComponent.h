#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "CheckableComponent.h"
#include "CheckableSubsystem.h"
#include "VisionComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTNEIGHBOR_A2_API UVisionComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	UVisionComponent();

protected:
	virtual void BeginPlay() override;
	UPROPERTY(Transient) TWeakObjectPtr<UCheckableSubsystem> sys;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// PROPERTIES //
	UPROPERTY(BlueprintReadWrite, EditAnywhere) float FOV = 80;
	UPROPERTY(BlueprintReadWrite, EditAnywhere) float MinViewDistance = 50;
	UPROPERTY(BlueprintReadWrite, EditAnywhere) float MaxViewDistance = 2000;


	TMap<TWeakObjectPtr<UCheckableComponent>, float> InViewCheckables;


	// FUNCTIONS //

	UFUNCTION(BlueprintCallable) void UpdateVision();
	UFUNCTION(BlueprintCallable) TArray<UCheckableComponent*> GetAllCheckablesInRange();
	UFUNCTION(BlueprintCallable) void FilterCheckablesByTrace(TArray<UCheckableComponent*>& toFilter);
	UFUNCTION(BlueprintCallable) bool IsCheckableTraceVisible(UCheckableComponent* Comp);
	UFUNCTION(BlueprintCallable) const TMap<UCheckableComponent*, float> GetInViewCheckables();
};
