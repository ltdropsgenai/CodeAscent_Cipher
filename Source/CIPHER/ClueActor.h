// Copyright CIPHER. A physical clue in the room the codebreaker walks up to and examines.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "CipherTypes.h"
#include "ClueActor.generated.h"

class UStaticMeshComponent;
class UCipherProgress;

UCLASS()
class CIPHER_API AClueActor : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	AClueActor();

	// Matches a row in the Clue DataTable.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cipher") FName ClueId;

	// IInteractable
	virtual FText GetFocusPrompt_Implementation() const override;
	virtual ECipherFocus GetFocusType_Implementation() const override { return ECipherFocus::Clue; }
	virtual bool CanInteract_Implementation() const override;
	virtual void Interact_Implementation(ACipherCharacter* Interactor) override;

	// Blueprint hooks for presentation (highlight the object, open the clue reader UI).
	UFUNCTION(BlueprintImplementableEvent, Category = "Cipher") void OnBecameActive();
	UFUNCTION(BlueprintImplementableEvent, Category = "Cipher") void OnExamined(const FCipherClueRow& Clue);
	UFUNCTION(BlueprintImplementableEvent, Category = "Cipher") void OnSolvedVisual();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cipher")
	TObjectPtr<UStaticMeshComponent> Mesh;

	// Soft glow / decal you toggle on when the clue becomes active (set in BP).
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cipher")
	TObjectPtr<class UPointLightComponent> Glow;

	UFUNCTION() void HandleClueRevealed(FName RevealedId);

	UCipherProgress* GetProgress() const;
};
