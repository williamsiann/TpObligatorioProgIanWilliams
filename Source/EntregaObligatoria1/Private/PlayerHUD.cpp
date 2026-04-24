// Fill out your copyright notice in the Description page of Project Settings.

#include "PlayerHUD.h"
#include "Components/ProgressBar.h"


void UPlayerHUD::ActualizarVida(float VidaActual, float VidaMaxima)
{
	// Verificamos que la barra exista y que la vida máxima no sea cero (para evitar errores matemáticos)
	if (BarraVida && VidaMaxima > 0.f)
	{
		BarraVida->SetPercent(VidaActual / VidaMaxima);
	}
}

