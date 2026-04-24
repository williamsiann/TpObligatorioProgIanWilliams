
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "PlayerHUD.h"
#include "EntregaObligatoria1Character.generated.h"


class USpringArmComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(abstract)
class AEntregaObligatoria1Character : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
protected:
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MouseLookAction;


	//-----------------------------------------------------
	
	// vida máxima
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Salud")
	float VidaMaxima = 100.0f;

	// 4 La vida actual 
	UPROPERTY(ReplicatedUsing = OnRep_VidaActual, EditAnywhere, BlueprintReadWrite, Category = "Salud")
	float VidaActual = 100.0f;

	UFUNCTION()
	void OnRep_VidaActual();
	
	//----------------------------------------------------

public:
	AEntregaObligatoria1Character();

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UPlayerHUD> WidgetHUDClase;

	UPROPERTY()
	UPlayerHUD* MiHUD;

protected:
	
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void Move(const FInputActionValue& Value);

	void Look(const FInputActionValue& Value);
	
	virtual void BeginPlay() override;

	// 2.
	UFUNCTION(Client, Reliable)
	void Client_MostrarMensajeCuracion();
	

public:
	
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);
	
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoLook(float Yaw, float Pitch);
	
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();
	
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();


	//----------------------------------
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	void ActualizarInterfazVida();

public:

	//-----------------------------------------------
	
	// Función al presionar la E
	UFUNCTION(BlueprintCallable, Category = "Interacción")
	void IntentarCurarse();
	
	// 1. RPC
    UFUNCTION(Server, Reliable)
    void Server_IntentarCurarse();

	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
	
};

