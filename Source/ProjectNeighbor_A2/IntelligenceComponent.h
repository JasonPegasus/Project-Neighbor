#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NoiseListener.h"
#include "IntelligenceComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTNEIGHBOR_A2_API UIntelligenceComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UIntelligenceComponent();

protected:
	virtual void BeginPlay() override;

	UPROPERTY() TWeakObjectPtr<UNoiseListener> listener;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
