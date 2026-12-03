#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "NoiseSubsystem.generated.h"

/**
 * 
 */

UENUM(BlueprintType)
enum class ENoiseType : uint8 { Other, ItemHit, Breaking, Footstep, Action };

USTRUCT(BlueprintType)
struct FNoise
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadOnly) int32 Id = INDEX_NONE;
    UPROPERTY(BlueprintReadOnly) FVector Position = FVector::ZeroVector;
    UPROPERTY(BlueprintReadOnly) float Radius = 0.f;
    UPROPERTY(BlueprintReadOnly) ENoiseType Type = ENoiseType::Other;
    UPROPERTY(BlueprintReadOnly) TWeakObjectPtr<AActor> Source;
    UPROPERTY(BlueprintReadOnly) float ExpireTime = -1.f; // < 0 = dura hasta StopNoise
    UPROPERTY(BlueprintReadOnly) bool bPlaying = true;
};

UCLASS()
class PROJECTNEIGHBOR_A2_API UNoiseSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, meta = (ReturnDisplayName = "Noise ID")) int32 PlayNoise(FVector Position, float Radius, ENoiseType Type = ENoiseType::Other, AActor* Source = nullptr, float Duration = 0.5f);
    UFUNCTION(BlueprintCallable) void StopNoise(int32 Id);

    // Filters Noises List by non-expired currently playing.
    UFUNCTION(BlueprintCallable) const TArray<FNoise> GetActiveNoises();
private:
    TArray<FNoise> Noises;
    int32 NextId = 0;
};
