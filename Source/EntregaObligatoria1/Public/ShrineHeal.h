// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ShrineHeal.generated.h"

UCLASS()
class ENTREGAOBLIGATORIA1_API AShrineHeal : public AActor
{
	GENERATED_BODY()
	
public:
	
	// Sets default values for this actor's properties
	AShrineHeal();


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	//---------------------------------------

	// La parte visual del santuario
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Componentes")
	class UStaticMeshComponent* MallaSantuario;

	// El área invisible que detecta si el jugador está cerca
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Componentes")
	class USphereComponent* AreaDeteccion;

	// Función que cambia el color a verde o rojo en los clientes
	UFUNCTION()
	void OnRep_EstaDisponible();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual")
	class UMaterialInterface* MaterialDisponible;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual")
	class UMaterialInterface* MaterialCooldown;
	
	UPROPERTY(EditAnywhere, Category = "Sonidos")
	class USoundBase* SonidoCuracion;
	
	// 3. El NetMulticast
	UFUNCTION(NetMulticast, Reliable)
	void Multi_ReproducirSonidoCuracion();

public:
	
	virtual void Tick(float DeltaTime) override;
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	void IniciarCooldown();
	
	void TerminarCooldown();
	
	FTimerHandle TemporizadorCooldown;


	// 4
	UPROPERTY(ReplicatedUsing = OnRep_EstaDisponible)
	bool bEstaDisponible;
};
