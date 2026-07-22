// Copyright CIPHER. The locked blast door. Walk up, examine to open the keypad; a
// correct anagram unbolts it and opens onto the corridor to the next room.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "CipherTypes.h"
#include "DoorActor.generated.h"

class UStaticMeshComponent;
class UCipherProgress;

UCLASS()
class CIPHER_API ADoorActor : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	ADoorActor();

	// IInteractable
	virtual FText GetFocusPrompt_Implementation() const override;
	virtual ECipherFocus GetFocusType_Implementation() const override { return ECipherFocus::Door; }
	virtual bool CanInteract_Implementation() const override { return true; }
	virtual void Interact_Implementation(ACipherCharacter* Interactor) override;

	// Called by the anagram UI when the player submits an arrangement.
	UFUNCTION(BlueprintCallable, Category = "Cipher") bool SubmitPassword(const FString& Attempt);

	// BP hooks: open the keypad/anagram widget; play the mechanical open + travel.
	UFUNCTION(BlueprintImplementableEvent, Category = "Cipher") void OnOpenKeypad(const FString& AvailableLetters, const FText& Hint);
	UFUNCTION(BlueprintImplementableEvent, Category = "Cipher") void OnWrong();
	UFUNCTION(BlueprintImplementableEvent, Category = "Cipher") void OnOpened();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cipher")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UCipherProgress* GetProgress() const;
};
