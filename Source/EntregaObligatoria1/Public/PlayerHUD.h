// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerHUD.generated.h"

UCLASS()
class UPlayerHUD : public UUserWidget
{
	GENERATED_BODY()

public:
	
	// El nombre "BarraVida" debe ser IDÉNTICO al nombre que le pusiste en el editor de Unreal
	UPROPERTY(meta = (BindWidget))
	class UProgressBar* BarraVida;

	// Función que llamaremos para actualizar el dibujo
	void ActualizarVida(float VidaActual, float VidaMaxima);

	// Esto le avisa al Personaje que la UI tiene esta función
    UFUNCTION(BlueprintImplementableEvent, Category = "UI")
    void MostrarMensajeCuracionUI();
};