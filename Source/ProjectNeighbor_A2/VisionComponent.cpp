
#include "VisionComponent.h"
#include "CheckableComponent.h"
#include "DrawDebugHelpers.h"

UVisionComponent::UVisionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.1f;
}


void UVisionComponent::BeginPlay()
{
	Super::BeginPlay();
	if (UCheckableSubsystem* Subsystem = GetWorld()->GetSubsystem<UCheckableSubsystem>())
	{ sys = Subsystem; }
}


void UVisionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	UpdateVision();
}

void UVisionComponent::UpdateVision()
{
	if (!sys.IsValid()) { return; }
	TArray<UCheckableComponent*> found = GetAllCheckablesInRange();
	FilterCheckablesByTrace(found);
	for (UCheckableComponent* vis : found) 
	{
		InViewCheckables.FindOrAdd(vis, 0);
	}
}

TArray<UCheckableComponent*> UVisionComponent::GetAllCheckablesInRange()
{
	TArray<UCheckableComponent*> found;

	for (const TWeakObjectPtr<UCheckableComponent>& compWeak : sys->GetCachedCheckables())
	{
		if (UCheckableComponent* Checkable = compWeak.Get())
		{ 
			if(FVector::DistSquared(Checkable->GetOwner()->GetActorLocation(), GetComponentLocation()) <= FMath::Square(MaxViewDistance))
			{ found.Add(Checkable); }
		}
	}
	return found;
}

void UVisionComponent::FilterCheckablesByTrace(TArray<UCheckableComponent*>& toFilter)
{
	toFilter.RemoveAllSwap([this](UCheckableComponent* comp) { return (!comp->Visible || !IsCheckableTraceVisible(comp)); });
}

bool UVisionComponent::IsCheckableTraceVisible(UCheckableComponent* Comp)
{
	FCollisionQueryParams params;
	params.AddIgnoredActor(GetOwner());
	params.AddIgnoredActor(Comp->GetOwner());

	for (FVector pos : Comp->GetAllViewPointLocations()) 
	{
		if (GetWorld()->LineTraceTestByChannel(GetComponentLocation(), pos, ECC_GameTraceChannel4, params))
		{ return false; }
	}

	return true;
}

const TMap<UCheckableComponent*, float> UVisionComponent::GetInViewCheckables()
{
    TMap<UCheckableComponent*, float> Result;
    for (const auto& Pair : InViewCheckables)
    {
        if (Pair.Key.IsValid())
        {
            Result.Add(Pair.Key.Get(), Pair.Value);
        }
    }
    return Result;
}