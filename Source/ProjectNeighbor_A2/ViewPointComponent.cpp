#include "ViewPointComponent.h"

UViewPointComponent::UViewPointComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}


void UViewPointComponent::BeginPlay()
{
	Super::BeginPlay();
	SetUsingAbsoluteLocation(isNotFollower);
	initialOffset = GetRelativeLocation();
}


void UViewPointComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

void UViewPointComponent::UpdateLocation()
{
	if (isNotFollower)
	{ SetWorldLocation(GetOwner()->GetActorTransform().TransformPosition(initialOffset)); }
}

