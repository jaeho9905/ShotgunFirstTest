#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GunData.generated.h"

UCLASS()
class CHARACTERCLASS_API UGunData : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Recoil")
	class UCurveFloat* RecoilCurve;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Recoil")
	float RecoilIntensity = -2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effect")
	TSubclassOf<class UCameraShakeBase> GunShakeClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stat")
	float ShootRange = 5000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stat")
	bool bIsAutoFire = false;

	UPROPERTY(EditAnywhere, Category = "Stat")
	float FireDelay;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Info")
	FString GunName;
};
