#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "ViewPointComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTNEIGHBOR_A2_API UViewPointComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	UViewPointComponent();

protected:
	virtual void BeginPlay() override;
	virtual void OnRegister() override;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(BlueprintReadWrite, EditAnywhere) bool isNotFollower;
	UPROPERTY(BlueprintReadWrite, EditAnywhere) bool pointEnabled = true;
	UPROPERTY(BlueprintReadOnly) FVector initialOffset;

	UFUNCTION(BlueprintCallable) void UpdateLocation();
		
};
