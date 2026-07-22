// Copyright CIPHER.
#include "DoorActor.h"
#include "CipherProgress.h"
#include "CipherCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/GameInstance.h"

ADoorActor::ADoorActor()
{
	PrimaryActorTick.bCanEverTick = false;
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);
	Mesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

UCipherProgress* ADoorActor::GetProgress() const
{
	const UGameInstance* GI = GetGameInstance();
	return GI ? GI->GetSubsystem<UCipherProgress>() : nullptr;
}

FText ADoorActor::GetFocusPrompt_Implementation() const
{
	return NSLOCTEXT("Cipher", "TryDoor", "Try the door");
}

void ADoorActor::Interact_Implementation(ACipherCharacter* /*Interactor*/)
{
	UCipherProgress* P = GetProgress();
	if (!P) return;

	FCipherRoomRow Room;
	P->GetRoomRow(Room);
	// Even with no letters yet, opening the keypad is the beat that teaches the player
	// they need a six-letter callsign — the UI shows the empty boxes + hint.
	OnOpenKeypad(P->GetAvailableLetters(), Room.LockHint);
}

bool ADoorActor::SubmitPassword(const FString& Attempt)
{
	UCipherProgress* P = GetProgress();
	if (!P) return false;

	if (P->CheckPassword(Attempt))
	{
		OnOpened();       // BP: mechanical unbolt + door swing + corridor travel
		P->SolveRoom();   // broadcasts OnRoomSolved (GameMode handles level travel)
		return true;
	}
	OnWrong();
	return false;
}
