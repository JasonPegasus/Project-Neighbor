
#include "NoiseListener.h"
#include "NoiseSubsystem.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "SmartPhysicalMaterial.h"

UNoiseListener::UNoiseListener()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.1f;
}

void UNoiseListener::BeginPlay()
{
	Super::BeginPlay();
	noiseSys = GetWorld()->GetSubsystem<UNoiseSubsystem>();
}


void UNoiseListener::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	TArray<FHeardNoise> heardNoises;

	for (const FNoise& ns : noiseSys->GetActiveNoises())
	{
		if (!ns.bPlaying) continue;
		const FVector noisePos = ns.GetPosition();
		const float distsq = FVector::DistSquared(GetComponentLocation(), noisePos);
		if (distsq > FMath::Square(ns.Radius)) continue;

		FHeardNoise heard;
		heard.Noise = ns;
		// Snapshot: freeze the position where it was heard, so it stops following the source.
		heard.Noise.Position = noisePos;
		heard.Noise.bFollowSource = false;

		TArray<FHitResult> hits;
		FCollisionQueryParams collisionParams;
		collisionParams.AddIgnoredActor(GetOwner());
		collisionParams.bReturnPhysicalMaterial = true;
		if (ns.Source.IsValid()){ collisionParams.AddIgnoredActor(ns.Source.Get()); }
		GetWorld()->LineTraceMultiByChannel(hits, noisePos, GetComponentLocation(), ECC_GameTraceChannel6, collisionParams);

		float soundVol = 1;

		for (const FHitResult& h : hits)
		{
			if (UPhysicalMaterial* PhysMat = h.PhysMaterial.Get())
			{
				if (USmartPhysicalMaterial* SmartMat = Cast<USmartPhysicalMaterial>(PhysMat))
				{ soundVol *= SmartMat->SoundPassMuffleMultiplier; }
				else
				{ soundVol *= 0.75f; }
			}
		}

		float dist = FMath::Sqrt(distsq);
		heard.Distance = dist;

		heard.Importance = TypeImportanceMultipliers.FindRef(ns.Type) * (1.0f - dist / ns.Radius) * soundVol;

		heardNoises.Add(heard);
	}
	heardNoises.Sort([](const FHeardNoise& A, const FHeardNoise& B) { return A.Importance > B.Importance; });

	OnListenerTick.Broadcast(heardNoises);
}

