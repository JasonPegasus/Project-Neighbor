#include "ViewPointComponent.h"
#include "Components/BillboardComponent.h"

UViewPointComponent::UViewPointComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
#if WITH_EDITORONLY_DATA
	bVisualizeComponent = true;
#endif
}


void UViewPointComponent::BeginPlay()
{
	Super::BeginPlay();
	SetUsingAbsoluteLocation(isNotFollower);
	initialOffset = GetRelativeLocation();
}

void UViewPointComponent::OnRegister()
{
	Super::OnRegister(); // acá se crea el SpriteComponent

#if WITH_EDITORONLY_DATA
	if (SpriteComponent)
	{
		SpriteComponent->SetSprite(LoadObject<UTexture2D>(nullptr, TEXT("/Engine/EditorResources/SequenceRecorder/RecordingIndicator.RecordingIndicator")));
		SpriteComponent->bIsScreenSizeScaled = false;
		SpriteComponent->SetRelativeScale3D(FVector(0.4f));
	}
#endif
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

