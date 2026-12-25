#include "CheckableComponent.h"
#include "CheckableSubsystem.h"
#include "ViewPointComponent.h"

UCheckableComponent::UCheckableComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.TickInterval = 0.1f;
}


void UCheckableComponent::BeginPlay()
{
	Super::BeginPlay();
	UpdateViewPoints();
	if (UCheckableSubsystem* Subsystem = GetWorld()->GetSubsystem<UCheckableSubsystem>())
	{ Subsystem->CacheComponent(this); }
}

void UCheckableComponent::EndPlay(const EEndPlayReason::Type EndPlayReason) 
{
	if (UWorld* world = GetWorld())
	if (UCheckableSubsystem* Subsystem = world->GetSubsystem<UCheckableSubsystem>())
	Subsystem->UnCacheComponent(this);
}

void UCheckableComponent::UpdateViewPoints()
{
	viewPoints.Empty();
	if (AActor* own = GetOwner())
	{ own->GetComponents<UViewPointComponent>(viewPoints); }
}

TArray<FVector> UCheckableComponent::GetAllViewPointLocations()
{
	TArray<FVector> temp;
	temp.Reserve(viewPoints.Num() + (alwaysUsePivotVP ? 1 : 0));

	if (alwaysUsePivotVP || viewPoints.Num() <= 0) { temp.Add(GetOwner()->GetActorLocation()); }
	for (UViewPointComponent* vp : viewPoints)
	{
		if (vp->pointEnabled)
		{ temp.Add(vp->GetComponentLocation()); }
	}
	return temp;
}



void UCheckableComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}