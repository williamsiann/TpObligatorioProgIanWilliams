#include "ShrineHeal.h"

#include "EntregaObligatoria1Character.h"
#include "Net/UnrealNetwork.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AShrineHeal::AShrineHeal()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//-----------------------
	// Fundamental: Le decimos a Unreal que este objeto viaja por la red
	bReplicates = true; 

	// 1. Creamos la malla (la parte visual) y la hacemos la raíz del objeto
	MallaSantuario = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaSantuario"));
	RootComponent = MallaSantuario;

	// 2. Creamos el área de detección y la pegamos a la malla
	AreaDeteccion = CreateDefaultSubobject<USphereComponent>(TEXT("AreaDeteccion"));
	AreaDeteccion->SetupAttachment(RootComponent);
	AreaDeteccion->InitSphereRadius(300.0f); // 200 es el tamaño del área, podés cambiarlo luego

	// 3. El santuario arranca disponible por defecto
	bEstaDisponible = true;

}

// Called when the game starts or when spawned
void AShrineHeal::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AShrineHeal::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// 4.
void AShrineHeal::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// Esta línea es la que activa la sincronización por red
	DOREPLIFETIME(AShrineHeal, bEstaDisponible);
}


// 5
void AShrineHeal::OnRep_EstaDisponible()
{
	// Verificamos que la malla exista
    if (MallaSantuario)
    {
        if (bEstaDisponible && MaterialDisponible)
        {
            // Se pone verde (o el material que le asignemos)
            MallaSantuario->SetMaterial(0, MaterialDisponible);
        }
        else if (!bEstaDisponible && MaterialCooldown)
        {
            // Se pone rojo
            MallaSantuario->SetMaterial(0, MaterialCooldown);
        }
    }
}

void AShrineHeal::IniciarCooldown()
{
	if (!HasAuthority()) return;
	
	bEstaDisponible = false;
	
	OnRep_EstaDisponible();

	// 3 MULTICAST
	Multi_ReproducirSonidoCuracion();
	
	GetWorld()->GetTimerManager().SetTimer(TemporizadorCooldown, this, &AShrineHeal::TerminarCooldown, 5.0f, false);
}

void AShrineHeal::TerminarCooldown()

{
	if (!HasAuthority()) return;
	
	bEstaDisponible = true;
	
	OnRep_EstaDisponible();

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("Santuario: Cooldown terminado verde."));
	}
}


// 3
void AShrineHeal::Multi_ReproducirSonidoCuracion_Implementation()
{
	if (SonidoCuracion)
	{
		UGameplayStatics::PlaySoundAtLocation(this, SonidoCuracion, GetActorLocation());
	}
}

//hola prueba para subir a github