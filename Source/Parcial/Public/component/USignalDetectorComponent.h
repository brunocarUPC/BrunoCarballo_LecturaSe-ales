// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FSignalData.h"
#include "USignalDetectorComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnsignalDetectedSignature, FSignalData, SignalInfo);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PARCIAL_API UUSignalDetectorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UUSignalDetectorComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	UFUNCTION(BlueprintCallable, Category="Signal Detector")
	void ToggleScanMode();
	
	UFUNCTION(BlueprintPure, Category="Signal Detector")
	float GetClosestSignalStrength();

	UPROPERTY(BlueprintAssignable, Category="Signal Detector")
	FOnsignalDetectedSignature OnSignalDetected;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Signal Detector")
	TArray<FSignalData> RegistroCodex;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Signal Detector")
	ESignalType FiltroActual;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Signal Detector")
	bool bUsarFiltro = false;

private:
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Signal Detector", meta = (AllowPrivateAccess = "true"))
	bool bIsScanModeActivate = false;
	
	FTimerHandle ScanTimerHandle;

	void PerformScan();

};


