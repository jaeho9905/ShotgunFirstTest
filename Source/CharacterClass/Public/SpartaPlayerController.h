//SpartaPlayerController.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SpartaPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;

UCLASS()
class CHARACTERCLASS_API ASpartaPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	ASpartaPlayerController();

	// 에디터에서 세팅할 IMC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputMappingContext* InputMappingContext;
	// IA_Move를 지정할 변수
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* MoveAction;
	// IA_Jump를 지정할 변수
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* JumpAction;
	// IA_Look를 지정할 변수
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* LookAction;
	// IA_Sprint를 지정할 변수
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* SprintAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* Item1Action;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* Item2Action;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* Item3Action;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* Item4Action;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* Item5Action;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* Item6Action;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* ViewAction;
	//// UMG 위젯 클래스를 에디터에서 할당받을 변수
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	//TSubclassOf<UUserWidget> HUDWidgetClass;
	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
	//UUserWidget* HUDWidgetInstance;

	//// 메뉴 UI
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu")
	//TSubclassOf<UUserWidget> MainMenuWidgetClass;
	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Menu")
	//UUserWidget* MainMenuWidgetInstance;

	//UFUNCTION(BlueprintPure, Category = "HUD")
	//UUserWidget* GetHUDWidget() const;
	//// HUD 표시
	//UFUNCTION(BlueprintCallable, Category = "HUD")
	//void ShowGameHUD();
	//// 메인 메뉴 표시
	//UFUNCTION(BlueprintCallable, Category = "Menu")
	//void ShowMainMenu(bool bIsRestart);
	//// 게임 시작
	//UFUNCTION(BlueprintCallable, Category = "Menu")
	//void StartGame();

protected:
	virtual void BeginPlay() override;
};
