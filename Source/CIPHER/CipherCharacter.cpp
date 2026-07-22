// Copyright CIPHER.
#include "CipherCharacter.h"
#include "InteractableInterface.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/OverlapResult.h" // FOverlapResult (UE5 moved it out of EngineTypes.h)
#include "Engine/Engine.h"        // GEngine on-screen prompts (greybox)

ACipherCharacter::ACipherCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;      // face travel direction
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
	GetCharacterMovement()->MaxWalkSpeed = 220.0f;                 // an unhurried, wary walk
	GetCharacterMovement()->BrakingDecelerationWalking = 1600.0f;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 300.0f;
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->SocketOffset = FVector(0.0f, 0.0f, 60.0f);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	Camera->bUsePawnControlRotation = false;
}

void ACipherCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (ULocalPlayer* LP = PC->GetLocalPlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsys = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			{
				if (DefaultMappingContext)
				{
					Subsys->AddMappingContext(DefaultMappingContext, 0);
				}
			}
		}
	}
}

void ACipherCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveAction)     EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ACipherCharacter::Move);
		if (LookAction)     EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &ACipherCharacter::Look);
		if (InteractAction) EIC->BindAction(InteractAction, ETriggerEvent::Started, this, &ACipherCharacter::DoInteract);
	}

	// Legacy fallback (keyboard+mouse+gamepad) — works with zero editor setup.
	PlayerInputComponent->BindAxis(TEXT("Cipher_MoveForward"), this, &ACipherCharacter::MoveForwardLegacy);
	PlayerInputComponent->BindAxis(TEXT("Cipher_MoveRight"), this, &ACipherCharacter::MoveRightLegacy);
	PlayerInputComponent->BindAxis(TEXT("Cipher_Turn"), this, &APawn::AddControllerYawInput);
	PlayerInputComponent->BindAxis(TEXT("Cipher_LookUp"), this, &APawn::AddControllerPitchInput);
	PlayerInputComponent->BindAction(TEXT("Cipher_Interact"), IE_Pressed, this, &ACipherCharacter::InteractLegacy);
}

void ACipherCharacter::MoveForwardLegacy(float Value)
{
	if (Controller && Value != 0.0f)
	{
		const FRotator YawRot(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
		AddMovementInput(FRotationMatrix(YawRot).GetUnitAxis(EAxis::X), Value);
	}
}

void ACipherCharacter::MoveRightLegacy(float Value)
{
	if (Controller && Value != 0.0f)
	{
		const FRotator YawRot(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
		AddMovementInput(FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y), Value);
	}
}

void ACipherCharacter::InteractLegacy()
{
	AActor* Focus = FocusedActor.Get();
	if (Focus && Focus->Implements<UInteractable>())
	{
		IInteractable::Execute_Interact(Focus, this);
	}
}

void ACipherCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	if (!Controller) return;

	const FRotator YawRot(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
	const FVector Forward = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
	const FVector Right = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);
	AddMovementInput(Forward, Axis.Y);
	AddMovementInput(Right, Axis.X);
}

void ACipherCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	AddControllerYawInput(Axis.X);
	AddControllerPitchInput(Axis.Y);
}

void ACipherCharacter::DoInteract(const FInputActionValue& /*Value*/)
{
	AActor* Focus = FocusedActor.Get();
	if (Focus && Focus->Implements<UInteractable>())
	{
		IInteractable::Execute_Interact(Focus, this);
	}
}

void ACipherCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateFocus();
}

void ACipherCharacter::UpdateFocus()
{
	// Pick the closest actionable interactable within range and roughly in front.
	const FVector Origin = GetActorLocation();
	const FVector Facing = GetActorForwardVector();

	AActor* Best = nullptr;
	float BestDist = InteractRange;

	TArray<AActor*> Overlaps;
	// Cheap proximity scan: iterate interactables via overlap sphere.
	TArray<FOverlapResult> Results;
	FCollisionShape Sphere = FCollisionShape::MakeSphere(InteractRange);
	if (GetWorld()->OverlapMultiByChannel(Results, Origin, FQuat::Identity, ECC_Visibility, Sphere))
	{
		for (const FOverlapResult& R : Results)
		{
			AActor* A = R.GetActor();
			if (!A || !A->Implements<UInteractable>()) continue;
			if (!IInteractable::Execute_CanInteract(A)) continue;

			const FVector To = A->GetActorLocation() - Origin;
			const float Dist = To.Size();
			if (Dist > InteractRange) continue;
			const float Dot = FVector::DotProduct(Facing, To.GetSafeNormal());
			if (Dot < FacingDotMin) continue;

			if (Dist < BestDist)
			{
				BestDist = Dist;
				Best = A;
			}
		}
	}

	if (Best != FocusedActor.Get())
	{
		FocusedActor = Best;
		if (Best)
		{
			OnFocusChanged(Best, IInteractable::Execute_GetFocusPrompt(Best), IInteractable::Execute_GetFocusType(Best));
		}
		else
		{
			OnFocusChanged(nullptr, FText::GetEmpty(), ECipherFocus::None);
		}
	}

	// Greybox on-screen prompt (refreshed each tick; clears when you walk away)
	// until the UMG HUD exists.
	if (GEngine)
	{
		if (AActor* F = FocusedActor.Get())
		{
			GEngine->AddOnScreenDebugMessage(777, 0.2f, FColor::Green,
				FString::Printf(TEXT("[E]  %s"), *IInteractable::Execute_GetFocusPrompt(F).ToString()));
		}
	}
}
