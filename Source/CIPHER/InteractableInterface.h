// Copyright CIPHER. Anything the codebreaker can walk up to and examine.
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CipherTypes.h"
#include "InteractableInterface.generated.h"

UINTERFACE(MinimalAPI, BlueprintType)
class UInteractable : public UInterface
{
	GENERATED_BODY()
};

class IInteractable
{
	GENERATED_BODY()

public:
	// Short prompt shown when this object is under the reticle (e.g. "Examine").
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Cipher|Interact")
	FText GetFocusPrompt() const;

	// What kind of focus this is, so the HUD can style it (clue vs door).
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Cipher|Interact")
	ECipherFocus GetFocusType() const;

	// True only when the object is currently actionable (e.g. a clue that has been
	// surfaced by the breadcrumb chain). Non-active objects don't show a prompt.
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Cipher|Interact")
	bool CanInteract() const;

	// Fired when the player presses interact while focused on this object.
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Cipher|Interact")
	void Interact(class ACipherCharacter* Interactor);
};
