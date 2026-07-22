// Copyright CIPHER.
#include "ClueActor.h"
#include "CipherProgress.h"
#include "CipherCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/GameInstance.h"

AClueActor::AClueActor()
{
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);
	Mesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block); // interaction trace

	Glow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Glow"));
	Glow->SetupAttachment(Mesh);
	Glow->SetIntensity(0.0f);
	Glow->SetLightColor(FLinearColor(1.0f, 0.63f, 0.24f)); // amber
	Glow->SetAttenuationRadius(120.0f);
}

UCipherProgress* AClueActor::GetProgress() const
{
	const UGameInstance* GI = GetGameInstance();
	return GI ? GI->GetSubsystem<UCipherProgress>() : nullptr;
}

void AClueActor::BeginPlay()
{
	Super::BeginPlay();
	if (UCipherProgress* P = GetProgress())
	{
		P->OnClueRevealed.AddDynamic(this, &AClueActor::HandleClueRevealed);
		if (P->IsRevealed(ClueId) && !P->IsSolved(ClueId))
		{
			OnBecameActive();
		}
		else if (P->IsSolved(ClueId))
		{
			OnSolvedVisual();
		}
	}
}

void AClueActor::HandleClueRevealed(FName RevealedId)
{
	if (RevealedId == ClueId)
	{
		OnBecameActive();
	}
}

FText AClueActor::GetFocusPrompt_Implementation() const
{
	return NSLOCTEXT("Cipher", "Examine", "Examine");
}

bool AClueActor::CanInteract_Implementation() const
{
	const UCipherProgress* P = GetProgress();
	return P && P->IsRevealed(ClueId) && !P->IsSolved(ClueId);
}

void AClueActor::Interact_Implementation(ACipherCharacter* /*Interactor*/)
{
	UCipherProgress* P = GetProgress();
	if (!P || !CanInteract_Implementation()) return;

	FCipherClueRow Row;
	if (P->GetClueRow(ClueId, Row))
	{
		P->SolveClue(ClueId);   // collect fragment + breadcrumb to next
		OnExamined(Row);        // BP opens the clue reader UI
		OnSolvedVisual();
	}
}
