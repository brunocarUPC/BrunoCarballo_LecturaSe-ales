// Fill out your copyright notice in the Description page of Project Settings.


#include "component/USignalDetectorComponent.h"
#include "FSignalData.h"
#include "Kismet/GameplayStatics.h"
#include "Interface/SignalSourceInterface.h"


// Sets default values for this component's properties
UUSignalDetectorComponent::UUSignalDetectorComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UUSignalDetectorComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

void UUSignalDetectorComponent::ToggleScanMode()
{
	bIsScanModeActivate = !bIsScanModeActivate;
	if(bIsScanModeActivate)
	{
		GetWorld()->GetTimerManager().SetTimer(ScanTimerHandle, this, &UUSignalDetectorComponent::PerformScan, 0.5f, true);
	}
	else
	{
		GetWorld()->GetTimerManager().ClearTimer(ScanTimerHandle);
	}
	bUsarFiltro = false;
}

float UUSignalDetectorComponent::GetClosestSignalStrength()
{
	if (!bUsarFiltro)
	{
		return 0.0f;
	}
	AActor* MyOwner = GetOwner();
	if (!MyOwner) 
		return 0.0f;
	
	TArray<AActor*> SenalesEncontradas;
	UGameplayStatics::GetAllActorsWithInterface(GetWorld(), USignalSourceInterface::StaticClass(), SenalesEncontradas);
	float DistanciaMaxima = 2000.0f;
	float DistanciaMasCercana = DistanciaMaxima;

	for (AActor* SenalActor : SenalesEncontradas)
	{
		FSignalData Data = ISignalSourceInterface::Execute_GetSignalInfo(SenalActor);
			if (bUsarFiltro && Data.SignalType != FiltroActual)
			{
				continue;
			}
		float Distancia = FVector::Dist(MyOwner->GetActorLocation(), SenalActor->GetActorLocation());
			if (Distancia < DistanciaMasCercana)
			{
			DistanciaMasCercana = Distancia;
			}
	}
	float FuerzaSenal = 1.0f - (DistanciaMasCercana / DistanciaMaxima);
	return FMath::Clamp(FuerzaSenal, 0.0f, 1.0f);
}


void UUSignalDetectorComponent::PerformScan()
{
	AActor* Actor = GetOwner();
	if(!Actor)
	{
		return;
	}
	FVector Start = Actor->GetActorLocation();
	FVector End = Start + (Actor->GetActorForwardVector() * 1000.0f);
	FHitResult HitInfo;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Actor);
	if (GetWorld()->LineTraceSingleByChannel(HitInfo, Start, End, ECC_Visibility, Params))
	{
		AActor* HitActor = HitInfo.GetActor();
		if (HitActor)
		{
			if (HitActor->Implements<USignalSourceInterface>())
			{
				FSignalData DataDetectada = ISignalSourceInterface::Execute_GetSignalInfo(HitActor);
				if (!bUsarFiltro)
				{
					return;
				}
				if (DataDetectada.SignalType != FiltroActual)
				{
					return;
				}
				if (bUsarFiltro && DataDetectada.SignalType != FiltroActual)
				{
					return;
				}
				bool bYaExiste = false;
				for (const FSignalData& DatoGuardado : RegistroCodex)
				{
					if (DatoGuardado.ItemID == DataDetectada.ItemID)
					{
						bYaExiste = true;
						break;
					}
				}
				if (!bYaExiste)
				{
					RegistroCodex.Add(DataDetectada);
					OnSignalDetected.Broadcast(DataDetectada);
				}
			}
		}
	}
}




