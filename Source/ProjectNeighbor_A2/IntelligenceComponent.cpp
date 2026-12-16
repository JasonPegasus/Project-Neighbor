#include "IntelligenceComponent.h"
#include "NoiseListener.h"
#include "VisionComponent.h"

UIntelligenceComponent::UIntelligenceComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.1f;
}


void UIntelligenceComponent::BeginPlay()
{
	Super::BeginPlay();
	listener = GetOwner()->FindComponentByClass<UNoiseListener>();
	vision = GetOwner()->FindComponentByClass<UVisionComponent>();
}


void UIntelligenceComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
}