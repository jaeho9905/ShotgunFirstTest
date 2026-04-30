//SpartaCharacter.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Components/TimelineComponent.h"
#include "SpartaCharacter.generated.h"



class USpringArmComponent;
class UCameraComponent;
class UGunData;
struct FInputActionValue;
//class UWidgetComponent;
//class UInputActionValue;


UCLASS()
class CHARACTERCLASS_API ASpartaCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ASpartaCharacter();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    USpringArmComponent* SpringArmComp;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    UCameraComponent* CameraComp;


    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
    class UGunData* CurrentGunData;
    // 펌프샷건
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
    class UGunData* PumpShotgunData;
    // 자동샷건
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
    class UGunData* AutoShotgunData;

    

    UFUNCTION(BlueprintCallable, Category = "Shotgun")
    void StartFire();
    UFUNCTION(BlueprintCallable, Category = "Shotgun")
    void StopFire();



protected:

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    UFUNCTION()
    void Move(const FInputActionValue& value);
    UFUNCTION()
    void StartJump(const FInputActionValue& value);
    UFUNCTION()
    void StopJump(const FInputActionValue& value);
    UFUNCTION()
    void Look(const FInputActionValue& value);
    UFUNCTION()
    void StartSprint(const FInputActionValue& value);
    UFUNCTION()
    void StopSprint(const FInputActionValue& value);


    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> HUDWidgetClass;

    UPROPERTY()
    UUserWidget* HUDWidgetInstance;

    virtual float TakeDamage
    (
        float DamageAmount,
        struct FDamageEvent const& DamageEvent,
        class AController* EventInstigator,
        AActor* DamageCauser
    ) override;



    void UseItem1() { ProcessItemUse(1); }
    void UseItem2() { ProcessItemUse(2); }
    void UseItem3() { ProcessItemUse(3); }
    void UseItem4() { ProcessItemUse(4); }
    void UseItem5() { ProcessItemUse(5); }
    void UseItem6() { ProcessItemUse(6); }

    void ProcessItemUse(int32 ItemIndex);


    UFUNCTION()
    void HandleRecoilUpdate(float value);
    UFUNCTION()
    void OnRecoilFinished();
    
    void RepeatFire();
    void FireLogic();

    void UpdateWeaponUI();

    FTimeline RecoilTimeline;
    float LastRecoilValue;

    //FRotator StartRotation;

    FTimerHandle FireRateTimerHandle;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "shotgun")
    bool bIsFiring;
    bool bWaitingForNextShot;

    // 사망 처리 함수 (체력이 0 이하가 되었을 때 호출)
    //virtual void OnDeath();
    //void UpdateOverheadHP();

    void ToggleView();
    bool bIsFirstPerson;

    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UUserWidget> CrosshairWidgetClass;

    UPROPERTY()
    UUserWidget* CrosshairWidgetInstance;

    void SetupHUD();
private:
    float NormalSpeed;
    float SprintSpeedMultiplier;
    float SprintSpeed;
};