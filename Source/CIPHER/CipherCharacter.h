// Copyright CIPHER. The codebreaker you navigate through the bunker in third person.
// Walk up to a clue and the prompt appears; interact to examine it.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CipherTypes.h"
#include "CipherCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

UCLASS()
class CIPHER_API ACipherCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ACipherCharacter();

	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	// The interactable currently in focus (nearest, in front, actionable), or null.
	UFUNCTION(BlueprintCallable, Category = "Cipher") AActor* GetFocusedActor() const { return FocusedActor.Get(); }

	// HUD hooks: prompt text changed / focus type changed (clue vs door vs none).
	UFUNCTION(BlueprintImplementableEvent, Category = "Cipher")
	void OnFocusChanged(AActor* Focused, const FText& Prompt, ECipherFocus FocusType);

protected:
	virtual void BeginPlay() override;

	// --- Camera rig ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cipher")
	TObjectPtr<USpringArmComponent> SpringArm;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cipher")
	TObjectPtr<UCameraComponent> Camera;

	// --- Enhanced Input (assign the assets in the Character Blueprint) ---
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cipher|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cipher|Input")
	TObjectPtr<UInputAction> MoveAction;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cipher|Input")
	TObjectPtr<UInputAction> LookAction;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cipher|Input")
	TObjectPtr<UInputAction> InteractAction;

	// How close (cm) and how "in front" (dot) an interactable must be to focus.
	UPROPERTY(EditDefaultsOnly, Category = "Cipher|Interact") float InteractRange = 220.0f;
	UPROPERTY(EditDefaultsOnly, Category = "Cipher|Interact") float FacingDotMin = 0.2f;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void DoInteract(const FInputActionValue& Value);

	// Legacy axis/action fallbacks so keyboard+mouse works with no editor setup.
	void MoveForwardLegacy(float Value);
	void MoveRightLegacy(float Value);
	void InteractLegacy();

	void UpdateFocus();

	UPROPERTY() TWeakObjectPtr<AActor> FocusedActor;
};
