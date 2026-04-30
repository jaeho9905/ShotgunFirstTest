//SpartaCharacter.cpp
#include "SpartaCharacter.h"
#include "SpartaPlayerController.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Blueprint/UserWidget.h"
#include "Runtime/UMG/Public/UMG.h"
#include "GunData.h"
#include "Engine/DamageEvents.h"
#include "FireDamageType.h"
#include "TimerManager.h"

//#include "SpartaGameState.h"
//#include "Components/WidgetComponent.h"
//#include "Components/TextBlock.h"

ASpartaCharacter::ASpartaCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
    SpringArmComp->SetupAttachment(RootComponent);
    SpringArmComp->TargetArmLength = 300.0f;
    SpringArmComp->bUsePawnControlRotation = true;

    CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
    CameraComp->bUsePawnControlRotation = false;

    //OverheadWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("OverheadWidget"));
    //OverheadWidget->SetupAttachment(GetMesh());
    //OverheadWidget->SetWidgetSpace(EWidgetSpace::Screen);

    NormalSpeed = 600.0f;
    SprintSpeedMultiplier = 1.7f;
    SprintSpeed = NormalSpeed * SprintSpeedMultiplier;
    GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;

    bIsFiring = false;
    bWaitingForNextShot = false;
    LastRecoilValue = 0.0f;

    bIsFirstPerson = false;
    //// 초기 체력 설정
    //MaxHealth = 100.0f;
    //Health = MaxHealth;
}

void ASpartaCharacter::BeginPlay()
{
    Super::BeginPlay();

    SetupHUD();

    if (IsLocallyControlled() && HUDWidgetClass)
    {
        if (APlayerController* PC = Cast<APlayerController>(GetController()))
        {
            HUDWidgetInstance = CreateWidget<UUserWidget>(PC, HUDWidgetClass);
            if (HUDWidgetInstance)
            {
                HUDWidgetInstance->AddToViewport();
            }
        }
    }

    if (CurrentGunData)
    {
        UpdateWeaponUI();
    }
    FOnTimelineEvent FinishedDelegate;
    FinishedDelegate.BindUFunction(this, FName("OnRecoilFinished"));
    RecoilTimeline.SetTimelineFinishedFunc(FinishedDelegate);


    //UpdateOverheadHP();
}

void ASpartaCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    RecoilTimeline.TickTimeline(DeltaTime);
}

void ASpartaCharacter::StartFire()
{
    if (!CurrentGunData) return;

    if (!CurrentGunData->bIsAutoFire)
    {
        if (bIsFiring || bWaitingForNextShot) return;

        bIsFiring = true;
        bWaitingForNextShot = true;
        FireLogic();
    }
    else
    {
        FireLogic();
        float FireRate = CurrentGunData->FireDelay;
        GetWorldTimerManager().SetTimer(
            FireRateTimerHandle,
            this,
            &ASpartaCharacter::RepeatFire,
            FireRate,
            true);
    }
}

void ASpartaCharacter::RepeatFire()
{
    FireLogic();
}

void ASpartaCharacter::StopFire()
{
    GetWorldTimerManager().ClearTimer(FireRateTimerHandle);
}

void ASpartaCharacter::FireLogic()
{
    if (!CurrentGunData || !CurrentGunData->RecoilCurve) return;

    LastRecoilValue = 0.0f;

    if (CurrentGunData->GunShakeClass)
    {
        if (APlayerController* PC = Cast<APlayerController>(GetController()))
        {
            PC->ClientStartCameraShake(CurrentGunData->GunShakeClass);
        }
    }

    RecoilTimeline.Stop();
    FOnTimelineFloat UpdateDelegate;
    UpdateDelegate.BindUFunction(this, FName("HandleRecoilUpdate"));

    RecoilTimeline.AddInterpFloat(CurrentGunData->RecoilCurve, UpdateDelegate);
    RecoilTimeline.PlayFromStart();
}

void ASpartaCharacter::UpdateWeaponUI()
{
    if (HUDWidgetInstance && CurrentGunData)
    {
        UTextBlock* GunNameText = Cast<UTextBlock>(HUDWidgetInstance->GetWidgetFromName(TEXT("Txt_GunName")));
        if (GunNameText)
        {
            GunNameText->SetText(FText::FromString(CurrentGunData->GunName));
        }
    }
}

void ASpartaCharacter::SetupHUD()
{
    if (IsLocallyControlled() && Cast<APlayerController>(GetController()))
    {
        APlayerController* PC = Cast<APlayerController>(GetController()); 

        if (HUDWidgetClass)       
        {         
            HUDWidgetInstance = CreateWidget<UUserWidget>(PC, HUDWidgetClass);    
            if (HUDWidgetInstance) HUDWidgetInstance->AddToViewport(); 
        }      
        if (CrosshairWidgetClass) 
        {        
            CrosshairWidgetInstance = CreateWidget<UUserWidget>(PC, CrosshairWidgetClass);  
            if (CrosshairWidgetInstance)   
            {         
                CrosshairWidgetInstance->AddToViewport();    
                CrosshairWidgetInstance->SetVisibility(ESlateVisibility::Hidden); 
            }    
        }
    }
}

void ASpartaCharacter::ToggleView()
{
    bIsFirstPerson = !bIsFirstPerson; 

    if (bIsFirstPerson) 
    {
        SpringArmComp->TargetArmLength = 0.0f;
        SpringArmComp->SocketOffset = FVector(20.f, 0.f, 60.f); 
        bUseControllerRotationYaw = true; 
        
        if (CrosshairWidgetInstance) CrosshairWidgetInstance->SetVisibility(ESlateVisibility::Visible);

        if (GetMesh()) GetMesh()->SetOwnerNoSee(true); 
    }  
    else  
    {       
        SpringArmComp->TargetArmLength = 300.0f; 
        SpringArmComp->SocketOffset = FVector::ZeroVector;  
        bUseControllerRotationYaw = false;
        
        if (CrosshairWidgetInstance) CrosshairWidgetInstance->SetVisibility(ESlateVisibility::Hidden);
        
        if (GetMesh()) GetMesh()->SetOwnerNoSee(false);  
    }
}

void ASpartaCharacter::HandleRecoilUpdate(float value)
{
    if (!CurrentGunData) return;

    float CurrentTargetRecoil = value * CurrentGunData->RecoilIntensity;

    float RecoilDelta = CurrentTargetRecoil - LastRecoilValue;

    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        PC->AddPitchInput(-RecoilDelta);
    }
    LastRecoilValue = CurrentTargetRecoil;
}

void ASpartaCharacter::OnRecoilFinished()
{
    bIsFiring = false;
    LastRecoilValue = 0.0f;

    if (CurrentGunData && !CurrentGunData->bIsAutoFire)
    {
        // 연사 속도
        float PumpDelay = CurrentGunData->FireDelay;

        if (PumpDelay > 0.0f)
        {
            FTimerHandle DelayHandle;
            GetWorldTimerManager().SetTimer(DelayHandle,
                FTimerDelegate::CreateLambda([this]()
                    {
                        bWaitingForNextShot = false;
                    }), PumpDelay, false);
        }
        else
        {
            bWaitingForNextShot = false;
        }
    }
    else
    {
        bWaitingForNextShot = false;
    }
}

void ASpartaCharacter::ProcessItemUse(int32 ItemIndex)
{
    UE_LOG(LogTemp, Warning, TEXT("Item Key %d Pressed"), ItemIndex);
    if (ItemIndex == 1)
    {
        CurrentGunData = PumpShotgunData;
    }
    else if (ItemIndex == 2)
    {
        CurrentGunData = AutoShotgunData;
    }
    
    UpdateWeaponUI();
}

void ASpartaCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    
    UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
    if (!EnhancedInput) return;

    ASpartaPlayerController* PlayerController = Cast<ASpartaPlayerController>(GetController());
    if (!PlayerController) return;
    
    if (PlayerController->MoveAction)
    {
        EnhancedInput->BindAction(
            PlayerController->MoveAction,
            ETriggerEvent::Triggered,
            this,
            &ASpartaCharacter::Move
        ); 
    }  
    if (PlayerController->JumpAction)
    {   
        EnhancedInput->BindAction(
            PlayerController->JumpAction,
            ETriggerEvent::Triggered,
            this, 
            &ASpartaCharacter::StartJump
        );    
        EnhancedInput->BindAction(
            PlayerController->MoveAction, 
            ETriggerEvent::Completed, 
            this,
            &ASpartaCharacter::StopJump); 
    }
    if (PlayerController->LookAction) 
    {
        EnhancedInput->BindAction(
            PlayerController->LookAction,
            ETriggerEvent::Triggered,
            this,
            &ASpartaCharacter::Look
        ); 
    }
    if (PlayerController->SprintAction) 
    {
        EnhancedInput->BindAction(
            PlayerController->SprintAction, 
            ETriggerEvent::Triggered,
            this, 
            &ASpartaCharacter::StartSprint
        );     
        EnhancedInput->BindAction(
            PlayerController->SprintAction,
            ETriggerEvent::Completed,
            this,
            &ASpartaCharacter::StopSprint
        );   
    }

    if (PlayerController->Item1Action)   
    {      
        EnhancedInput->BindAction(
            PlayerController->Item1Action,
            ETriggerEvent::Started,
            this,
            &ASpartaCharacter::UseItem1
        );  
    } 
    if (PlayerController->Item2Action) 
    {    
        EnhancedInput->BindAction(
            PlayerController->Item2Action,
            ETriggerEvent::Started, 
            this, 
            &ASpartaCharacter::UseItem2
        );   
    }
    if (PlayerController->Item3Action)  
    {
        EnhancedInput->BindAction(
            PlayerController->Item3Action,
            ETriggerEvent::Started,
            this,
            &ASpartaCharacter::UseItem3
        );
    }
    if (PlayerController->Item4Action) 
    {  
        EnhancedInput->BindAction(
            PlayerController->Item4Action,
            ETriggerEvent::Started,
            this,
            &ASpartaCharacter::UseItem4
        );   
    }
    if (PlayerController->Item5Action) 
    {
        EnhancedInput->BindAction(
            PlayerController->Item5Action,
            ETriggerEvent::Started, 
            this,
            &ASpartaCharacter::UseItem5
        ); 
    }
    if (PlayerController->Item6Action) 
    {
        EnhancedInput->BindAction(
            PlayerController->Item6Action,
            ETriggerEvent::Started, 
            this, 
            &ASpartaCharacter::UseItem6
        ); 
    }
    if (PlayerController->ViewAction)
    {
        EnhancedInput->BindAction(
            PlayerController->ViewAction,
            ETriggerEvent::Started, 
            this,
            &ASpartaCharacter::ToggleView);
    }
}

void ASpartaCharacter::Move(const FInputActionValue& value)
{
    if (!Controller) return;

    const FVector2D MoveInput = value.Get<FVector2D>();

    if (!FMath::IsNearlyZero(MoveInput.X))
    {
        AddMovementInput(GetActorForwardVector(), MoveInput.X);
    }

    if (!FMath::IsNearlyZero(MoveInput.Y))
    {
        AddMovementInput(GetActorRightVector(), MoveInput.Y);
    }
}

void ASpartaCharacter::StartJump(const FInputActionValue& value)
{
    if (value.Get<bool>())
    {
        Jump();
    }
}

void ASpartaCharacter::StopJump(const FInputActionValue& value)
{
    if (!value.Get<bool>())
    {
        StopJumping();
    }
}

void ASpartaCharacter::Look(const FInputActionValue& value)
{
    FVector2D LookInput = value.Get<FVector2D>();

    AddControllerYawInput(LookInput.X);
    AddControllerPitchInput(LookInput.Y);
}

void ASpartaCharacter::StartSprint(const FInputActionValue& value)
{
    if (GetCharacterMovement())
    {
        GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
    }
}

void ASpartaCharacter::StopSprint(const FInputActionValue& value)
{
    if (GetCharacterMovement())
    {
        GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
    }
}


float ASpartaCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

    const UFireDamageType* FireDamage = DamageEvent.DamageTypeClass->GetDefaultObject<UFireDamageType>();

    if (FireDamage)
    {
        // 화상
        ActualDamage *= (1.f + FireDamage->ArmorPenetration);




        UE_LOG(LogTemp, Warning, TEXT("ByWorld Damage Received"));
    }

    /*if (EventInstigator)
    {
        UE_LOG(LogTemp, Warning, TEXT("Im Enemy!"));
    }*/

    // HP -= ActualDamage;

    return ActualDamage;
}








//float ASpartaCharacter::GetHealth() const
//{
//    return Health;
//}
//
//// 체력 회복 함수
//void ASpartaCharacter::AddHealth(float Amount)
//{
//    UE_LOG(LogTemp, Warning, TEXT("AddHealth called! Amount: %.0f, Health Before: %.0f"), Amount, Health);
//
//    Health = FMath::Clamp(Health + Amount, 0.0f, MaxHealth);
//
//    UE_LOG(LogTemp, Warning, TEXT("AddHealth finished! Health After: %.0f / %.0f"), Health, MaxHealth);
//
//    UpdateOverheadHP();
//}
//
//// 데미지 처리 함수
//float ASpartaCharacter::TakeDamage(
//    float DamageAmount,
//    FDamageEvent const& DamageEvent,
//    AController* EventInstigator,
//    AActor* DamageCauser)
//{
//    UE_LOG(LogTemp, Warning, TEXT("TakeDamage called! DamageAmount: %.0f, Health Before: %.0f"), DamageAmount, Health);
//
//    float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
//
//    Health = FMath::Clamp(Health - DamageAmount, 0.0f, MaxHealth);
//
//    UE_LOG(LogTemp, Warning, TEXT("TakeDamage finished! Health After: %.0f / %.0f"), Health, MaxHealth);
//
//    UpdateOverheadHP();
//
//    if (Health <= 0.0f)
//    {
//        OnDeath();
//    }
//
//    return ActualDamage;
//}
//
//// 사망 처리 함수
//void ASpartaCharacter::OnDeath()
//{
//    ASpartaGameState* SpartaGameState = GetWorld() ? GetWorld()->GetGameState<ASpartaGameState>() : nullptr;
//    if (SpartaGameState)
//    {
//        SpartaGameState->OnGameOver();
//    }
//}
//
//void ASpartaCharacter::UpdateOverheadHP()
//{
//    UE_LOG(LogTemp, Warning, TEXT("UpdateOverheadHP called - Health: %.0f / %.0f"), Health, MaxHealth);
//
//    if (!OverheadWidget)
//    {
//        UE_LOG(LogTemp, Error, TEXT("OverheadWidget is null"));
//        return;
//    }
//
//    UUserWidget* OverheadWidgetInstance = OverheadWidget->GetUserWidgetObject();
//    if (!OverheadWidgetInstance)
//    {
//        UE_LOG(LogTemp, Error, TEXT("OverheadWidgetInstance is null"));
//        return;
//    }
//
//    if (UTextBlock* HPText = Cast<UTextBlock>(OverheadWidgetInstance->GetWidgetFromName(TEXT("OverHeadHP"))))
//    {
//        HPText->SetText(FText::FromString(FString::Printf(TEXT("%.0f / %.0f"), Health, MaxHealth)));
//        UE_LOG(LogTemp, Warning, TEXT("HP text updated successfully"));
//    }
//    else
//    {
//        UE_LOG(LogTemp, Error, TEXT("Could not find TextBlock named OverHeadHP"));
//    }
//}