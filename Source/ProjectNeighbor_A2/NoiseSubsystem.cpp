#include "NoiseSubsystem.h"
#include "Kismet/GameplayStatics.h"

int32 UNoiseSubsystem::PlayNoise(FVector Position, float Radius, ENoiseType Type, AActor* Source, float Duration) 
{
	Noises.Add(FNoise{ 
		NextId, 
		Position, 
		Radius,
		Type, 
		Source, 
		Duration > 0 ? GetWorld()->GetTimeSeconds() + FMath::Max(Duration, 0.5f) : -1.f,
		true 
		});
	return NextId++;
}

const TArray<FNoise> UNoiseSubsystem::GetActiveNoises()
{
	Noises.RemoveAllSwap([time = GetWorld()->GetTimeSeconds()](const FNoise& perNoise) { return !(perNoise.bPlaying
		&& (perNoise.ExpireTime > 0 || time < perNoise.ExpireTime)); });
	return Noises;
}

void UNoiseSubsystem::StopNoise(int32 id) 
{
	Noises.FindByPredicate([id](const FNoise& perNoise){ return perNoise.Id == id; }) -> bPlaying = false;
}