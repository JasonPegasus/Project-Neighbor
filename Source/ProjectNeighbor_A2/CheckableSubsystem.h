#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "CheckableComponent.h"
#include "CheckableSubsystem.generated.h"

UCLASS()
class PROJECTNEIGHBOR_A2_API UCheckableSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(Transient) TArray<TWeakObjectPtr<UCheckableComponent>> CachedCheckableComponents;

public:

	const TArray<TWeakObjectPtr<UCheckableComponent>>& GetCachedCheckables();
	UFUNCTION(BlueprintCallable) void CacheComponent(UCheckableComponent* Component);
	UFUNCTION(BlueprintCallable) void UnCacheComponent(UCheckableComponent* Component);
	UFUNCTION(BlueprintCallable) void CacheActor(AActor* Actor);
	UFUNCTION(BlueprintCallable) void UnCacheActor(AActor* Actor);
};
