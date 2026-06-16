#pragma once

#include "CoreMinimal.h"
#include "FSignalData.generated.h"

class UTexture2D;

UENUM(BlueprintType)

enum class ESignalType : uint8
{
	EST_Radio UMETA(DisplayName = "Señal de Radio"), EST_Energia UMETA(DisplayName = "Señal de Energia"),
	EST_Sonido UMETA(DisplayName = "Señal de Sonido"), EST_Vibraciones UMETA(DisplayName = "Vibraciones"),
	EST_Anomalias UMETA(DisplayName = "Anomalias")
};

USTRUCT(BlueprintType)

struct FSignalData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FName ItemID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FText ItemName;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	UTexture2D* Icon;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	ESignalType SignalType;
	
	
	FSignalData()
	{
		ItemID = NAME_None;
		ItemName = FText::FromString("Empty");
		Icon = nullptr;
		SignalType = ESignalType::EST_Radio;
	}
	

};
