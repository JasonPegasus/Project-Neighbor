#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GameFramework/Actor.h"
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
    FVector Position = FVector::ZeroVector;
    UPROPERTY(BlueprintReadOnly) float Radius = 0.f;
    UPROPERTY(BlueprintReadOnly) ENoiseType Type = ENoiseType::Other;
    UPROPERTY(BlueprintReadOnly) TWeakObjectPtr<AActor> Source;
    UPROPERTY(BlueprintReadOnly) float ExpireTime = -1.f; // < 0 = dura hasta StopNoise
    UPROPERTY(BlueprintReadOnly) bool bPlaying = true;
    UPROPERTY(BlueprintReadOnly) bool bFollowSource = true;

    // Position is the original (fallback) position. Always read the effective one through GetPosition().
    FVector GetPosition() const
    {
        if (bFollowSource)
        {
            if (const AActor* src = Source.Get()) 
            { return src->GetActorLocation(); } 
        }
        return Position;
    }

    bool operator==(const FNoise& other) const { return Source.IsValid() && Source == other.Source; }
    bool operator!=(const FNoise& Other) const { return !(*this == Other); }
};

UCLASS()
class PROJECTNEIGHBOR_A2_API UNoiseSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, meta = (ReturnDisplayName = "New Noise")) 
    FNoise PlayNoise(FVector Position, float Radius, ENoiseType Type = ENoiseType::Other, AActor* Source = nullptr, float Duration = 0.5f, bool followSource = true);

    UFUNCTION(BlueprintCallable) void StopNoise(const FNoise& noise);

    UFUNCTION(BlueprintPure, Category = "Noise") static FVector GetNoisePosition(const FNoise& Noise) { return Noise.GetPosition(); }

    UFUNCTION(BlueprintCallable) const TArray<FNoise> GetActiveNoises();
private:
    TArray<FNoise> Noises;
    int32 NextId = 1;
};
