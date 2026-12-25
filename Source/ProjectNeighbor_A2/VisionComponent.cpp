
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
	InViewCheckables.Empty();
	if (!sys.IsValid()) { return; }
	TArray<UCheckableComponent*> found = GetAllCheckablesInRange();
	InViewCheckables = FilterCheckablesByPosition(found);
	FilterCheckablesByTrace(InViewCheckables);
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

TMap<TWeakObjectPtr<UCheckableComponent>, float> UVisionComponent::FilterCheckablesByPosition(TArray<UCheckableComponent*>& toFilter)
{
	TMap<TWeakObjectPtr<UCheckableComponent>, float> map;
	map.Reserve(toFilter.Num());
	for (UCheckableComponent* comp : toFilter) 
	{
		if (!IsValid(comp) || !comp->Visible) { continue; }
		float anglePerc = GetCheckableAnglePercentage(comp);
		if(anglePerc <= 0) { continue; }
		map.Add(comp, anglePerc);
	}
	return map;
}

float UVisionComponent::GetCheckableAnglePercentage(UCheckableComponent* Comp)
{
	const float halfFOV = FOV * 0.5f;
	if (!IsValid(Comp) || halfFOV <= 0.f) { return 0.f; }

	const float angle = FMath::RadiansToDegrees(FMath::Acos(GetCheckableDegreeAngle(Comp)));
	return FMath::Clamp(1.f - angle / halfFOV, 0.f, 1.f);
}

float UVisionComponent::GetCheckableDegreeAngle(UCheckableComponent* Comp)
{
	if (!IsValid(Comp)) { return -1.f; }

	const FVector Origin = GetComponentLocation();
	const FVector Forward = GetForwardVector();    
	float MaxDot = -1.f;

	for (const FVector& Pos : Comp->GetAllViewPointLocations())
	{
		MaxDot = FMath::Max(MaxDot, FVector::DotProduct(Forward, (Pos - Origin).GetSafeNormal()));
	}
	return FMath::Min(MaxDot, 1.f);    
}

void UVisionComponent::FilterCheckablesByTrace(TMap<TWeakObjectPtr<UCheckableComponent>, float>& toFilter)
{
	for (auto It = toFilter.CreateIterator(); It; ++It)
	{
		UCheckableComponent* Comp = It.Key().Get();     
		if (!Comp || !Comp->Visible || !IsCheckableTraceVisible(Comp))
		{
			It.RemoveCurrent();
		}
	}
}




bool UVisionComponent::IsCheckableTraceVisible(UCheckableComponent* Comp)
{
	FCollisionQueryParams params;
	params.AddIgnoredActor(GetOwner());
	params.AddIgnoredActor(Comp->GetOwner());

	for (FVector pos : Comp->GetAllViewPointLocations()) 
	{
		if (!GetWorld()->LineTraceTestByChannel(GetComponentLocation(), pos, ECC_GameTraceChannel4, params))
		{ return true; }
	}

	return false;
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