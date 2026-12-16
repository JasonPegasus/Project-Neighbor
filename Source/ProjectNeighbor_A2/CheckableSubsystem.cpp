#include "CheckableSubsystem.h"

const TArray<TWeakObjectPtr<UCheckableComponent>>& UCheckableSubsystem::GetCachedCheckables()
{
	CachedCheckableComponents.RemoveAllSwap([](const TWeakObjectPtr<UCheckableComponent>& Ptr) { return !Ptr.IsValid(); });
	return CachedCheckableComponents;
}

void UCheckableSubsystem::CacheComponent(UCheckableComponent* Component)
{
	if (!IsValid(Component)) { return; }
	CachedCheckableComponents.AddUnique(Component);
}

void UCheckableSubsystem::CacheActor(AActor* Actor)
{
	if (!IsValid(Actor)) { return; }
	if (UCheckableComponent* Component = Actor->FindComponentByClass<UCheckableComponent>()) 
	{ CacheComponent(Component); }
}

void UCheckableSubsystem::UnCacheComponent(UCheckableComponent* Component)
{
	if (!IsValid(Component)) { return; }
	CachedCheckableComponents.RemoveSwap(Component);
}

void UCheckableSubsystem::UnCacheActor(AActor* Actor)
{
	if (!IsValid(Actor)) { return; }
	if (UCheckableComponent* Component = Actor->FindComponentByClass<UCheckableComponent>())
	{ UnCacheComponent(Component); }
}