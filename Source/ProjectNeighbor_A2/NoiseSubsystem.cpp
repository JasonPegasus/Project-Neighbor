#include "NoiseSubsystem.h"
#include "Kismet/GameplayStatics.h"

FNoise UNoiseSubsystem::PlayNoise(FVector Position, float Radius, ENoiseType Type, AActor* Source, float Duration, bool followSource) 
{
	if (Source != nullptr) 
	{
		if (FNoise* found = Noises.FindByPredicate([Source](const FNoise& perNoise){return perNoise.Source == Source;}))
		{
			found->bPlaying = true;
			found->Position = Position;
			found->ExpireTime = (Duration < 0 || found->ExpireTime - GetWorld()->GetTimeSeconds() < 0)
				? -1.f : FMath::Max(GetWorld()->GetTimeSeconds() + Duration, found->ExpireTime);
			found->Radius = Radius;
			found->bFollowSource = followSource;
			return *found;
		}
	}

	FNoise pNoise = FNoise{
		NextId++,
		Position,
		Radius,
		Type,
		Source,
		Duration > 0 ? GetWorld()->GetTimeSeconds() + FMath::Max(Duration, 0.5f) : -1.f,
		true,
		followSource
	};
	Noises.Add(pNoise);
	return pNoise;
}

const TArray<FNoise> UNoiseSubsystem::GetActiveNoises()
{
	Noises.RemoveAllSwap([time = GetWorld()->GetTimeSeconds()](const FNoise& perNoise) { return !(perNoise.bPlaying
		&& (perNoise.ExpireTime < 0 || time < perNoise.ExpireTime)); });
	return Noises;
}

void UNoiseSubsystem::StopNoise(const FNoise& noise) 
{
	if (noise.Id == 1) return;
	if (FNoise* n = Noises.FindByPredicate([id = noise.Id](const FNoise& perNoise) { return perNoise.Id == id; })) 
	{ n->bPlaying = false; }
}