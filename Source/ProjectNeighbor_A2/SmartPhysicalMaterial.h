#pragma once

#include "CoreMinimal.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "Sound/SoundBase.h"
#include "SmartPhysicalMaterial.generated.h"

/**
 * 
 */

USTRUCT(BlueprintType)
struct FReactionSoundGroup
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds") USoundBase* CollisionHit;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds") USoundBase* StepWalk;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds") USoundBase* StepRun;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds") USoundBase* ShoeWalk;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds") USoundBase* ShoeRun;
};

UCLASS(BlueprintType, Blueprintable)
class PROJECTNEIGHBOR_A2_API USmartPhysicalMaterial : public UPhysicalMaterial
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FReactionSoundGroup ReactionSoundGroup;
	//Multiplies the sound wave amplitude by the desired number
	UPROPERTY(EditAnywhere, BlueprintReadWrite) float SoundPassMuffleMultiplier = 0.75f;
};
