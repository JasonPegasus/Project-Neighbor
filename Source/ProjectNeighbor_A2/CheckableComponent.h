#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ViewPointComponent.h"
#include "CheckableComponent.generated.h"


DECLARE_DYNAMIC_DELEGATE_RetVal(bool, FGetBoolDelegate);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDelegate);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTNEIGHBOR_A2_API UCheckableComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UCheckableComponent();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(BlueprintReadOnly) TArray<UViewPointComponent*> viewPoints;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable) void UpdateViewPoints();
	UFUNCTION(BlueprintCallable) TArray<FVector> GetAllViewPointLocations();

	UPROPERTY(BlueprintReadWrite, EditAnywhere) bool alwaysUsePivotVP = true;
	UPROPERTY(BlueprintReadWrite, EditAnywhere) float AttentionMultiplier = 1.0f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere) float CheckChance = 1.0f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere) bool Visible = true;
	UPROPERTY(BlueprintReadWrite, EditAnywhere) FGetBoolDelegate SuspiciousCheckerFunction;
	UPROPERTY(BlueprintReadWrite, EditAnywhere) FGetBoolDelegate DefaultStateCheckerFunction;
	UPROPERTY(BlueprintReadWrite, EditAnywhere) FDelegate ResetSuspectfulFunction;
	UPROPERTY(BlueprintReadWrite, EditAnywhere) FDelegate ResetToDefaultStateFunction;
};