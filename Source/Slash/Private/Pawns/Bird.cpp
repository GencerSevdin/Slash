// Fill out your copyright notice in the Description page of Project Settings.


#include "Pawns/Bird.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputSubsystems.h"

#include "Components/InputComponent.h"



// Sets default values
ABird::ABird()
{
 
	PrimaryActorTick.bCanEverTick = true;
	Capsule = CreateDefaultSubobject<UCapsuleComponent>("Capsule");
	Capsule->SetCapsuleHalfHeight(20.f);
	Capsule->SetCapsuleRadius(15.f);
	SetRootComponent(Capsule);
	
	BirdMesh = CreateDefaultSubobject<USkeletalMeshComponent>("SkeletalMesh");
	BirdMesh->SetupAttachment(Capsule);
	
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>("CameraBoom");
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 300.f;

	ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ViewCamera"));
	ViewCamera->SetupAttachment(CameraBoom);
	
}
void ABird::BeginPlay()
{
	Super::BeginPlay();
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(BirdMappingContext,0);
		}
	}
	MeshBaseRot = BirdMesh->GetRelativeRotation(); // base'i bir kez kaydet

}


void ABird::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{ 
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered,this, &ABird::MoveForward);
		EnhancedInputComponent->BindAction(RotateAction, ETriggerEvent::Triggered, this , &ABird::Turning);
		EnhancedInputComponent->BindAction(Altitude, ETriggerEvent::Triggered, this, &ABird::AltitudeGain);
	}
	
		
}
void ABird::MoveForward(const FInputActionValue& Value)
{
	const FVector Axis  = Value.Get<FVector>();
	FVector MoveForward = GetActorForwardVector();
	float DT = GetWorld()->GetDeltaSeconds();

	if (Controller && (Axis.X != 0.f))
	{
		AddMovementInput(MoveForward, Axis.X * DT * 70);
		UE_LOG(LogTemp, Display, TEXT("%f"), Axis.X);
	}
	
}

void ABird::Turning(const FInputActionValue& Value)
{
	// A/D ekseni Y olsun: A = -1, D = +1
	const FVector2D Axis = Value.Get<FVector2D>();
	float DT = GetWorld()->GetDeltaSeconds();
	UE_LOG(LogTemp, Display, TEXT("Bird is turning right now %f"), Axis.X * DT * 50);
	UE_LOG(LogTemp, Display, TEXT("Bird is down and up right now %f"), Axis.Y * DT * 50);
	float InputYaw = FMath::Clamp(Axis.X, -1.f, 1.f);
	AddControllerYawInput(InputYaw);
	AddControllerPitchInput(Axis.Y);
	
	
	if (Axis.X != 0.f)
	{
		
		//AddControllerRollInput(Axis.X * 15 *DT);
	}
	
	
}

void ABird::AltitudeGain(const FInputActionValue& Value)
{
	const float Axis = Value.Get<float>();
	FVector UpVector = GetActorUpVector();

	if (Controller && Axis !=0)
	{
		AddMovementInput(UpVector, Axis);
		UE_LOG(LogTemp, Display, TEXT("%f"), Axis);
	}
}


void ABird::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	
	
	
	
	
	
}


