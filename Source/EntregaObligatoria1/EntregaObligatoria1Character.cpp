// Copyright Epic Games, Inc. All Rights Reserved.

#include "EntregaObligatoria1Character.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "EntregaObligatoria1.h"
#include "Net/UnrealNetwork.h"
#include "ShrineHeal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerHUD.h"

AEntregaObligatoria1Character::AEntregaObligatoria1Character()
{
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	bReplicates = true;
	SetReplicateMovement(true);


	if (GetMesh())
	{
		GetMesh()->SetOwnerNoSee(false);
		GetMesh()->SetHiddenInGame(false);
	}

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;
	
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
}

void AEntregaObligatoria1Character::BeginPlay()
{
	Super::BeginPlay();

	// Solo creamos el HUD para el jugador que controla esta pantalla
	if (IsLocallyControlled() && WidgetHUDClase)
	{
		MiHUD = CreateWidget<UPlayerHUD>(GetWorld(), WidgetHUDClase);
		if (MiHUD)
		{
			MiHUD->AddToViewport();
			// Lo actualizamos por primera vez para que no empiece vacía
			ActualizarInterfazVida();
		}
	}
}

void AEntregaObligatoria1Character::ActualizarInterfazVida()
{
	if (MiHUD)
	{
		MiHUD->ActualizarVida(VidaActual, VidaMaxima);
	}
}

void AEntregaObligatoria1Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AEntregaObligatoria1Character::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AEntregaObligatoria1Character::Look);
		
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AEntregaObligatoria1Character::Look);
	}
	else
	{
		UE_LOG(LogEntregaObligatoria1, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AEntregaObligatoria1Character::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	DoMove(MovementVector.X, MovementVector.Y);
}

void AEntregaObligatoria1Character::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AEntregaObligatoria1Character::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void AEntregaObligatoria1Character::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AEntregaObligatoria1Character::DoJumpStart()
{
	Jump();
}

void AEntregaObligatoria1Character::DoJumpEnd()
{
	StopJumping();
}

//-----------------------------------------

// Le digo a Unreal qué variables viajan por la red
void AEntregaObligatoria1Character::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AEntregaObligatoria1Character, VidaActual);
}

void AEntregaObligatoria1Character::OnRep_VidaActual()
{
	ActualizarInterfazVida();
	
	if (GEngine)
	{
		FString Mensaje = FString::Printf(TEXT("Cliente: Vida actualizada a %f"), VidaActual);
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, Mensaje);
	}
}

//----------------------------------------------

// 1. 
void AEntregaObligatoria1Character::IntentarCurarse()
{
	Server_IntentarCurarse();
}

// 2.
void AEntregaObligatoria1Character::Server_IntentarCurarse_Implementation()
{
	if (!HasAuthority()) 
	{
		return; 
	}
	TArray<AActor*> SantuariosCercanos;
	GetOverlappingActors(SantuariosCercanos, AShrineHeal::StaticClass());

	if (SantuariosCercanos.Num() > 0)
	{
		AShrineHeal* Santuario = Cast<AShrineHeal>(SantuariosCercanos[0]);
		if (Santuario)
		{
			if (Santuario->bEstaDisponible == true && VidaActual < VidaMaxima)
			{
				VidaActual += 20.0f;

				Client_MostrarMensajeCuracion();
              
				if (VidaActual > VidaMaxima)
				{
					VidaActual = VidaMaxima;
				}
				
				ActualizarInterfazVida();

				Santuario->IniciarCooldown();

				if (GEngine)
				{
					GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Servidor: ¡Curación aplicada! Entrando en Cooldown."));
				}
			}
			else if (Santuario->bEstaDisponible == true && VidaActual >= VidaMaxima)
			{
				if (GEngine)
				{
					GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Servidor: No te curé porque tu vida ya está al 100%"));
				}
			}
		}
	}
}

// 2
void AEntregaObligatoria1Character::Client_MostrarMensajeCuracion_Implementation()
{
    if (MiHUD)
    {
        MiHUD->MostrarMensajeCuracionUI();
    }
}