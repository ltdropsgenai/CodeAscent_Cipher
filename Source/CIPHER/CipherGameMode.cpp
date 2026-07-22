// Copyright CIPHER.
#include "CipherGameMode.h"
#include "CipherCharacter.h"
#include "CipherProgress.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"

ACipherGameMode::ACipherGameMode()
{
	// Default to the C++ character; override with your BP_Codebreaker in the GameMode BP.
	DefaultPawnClass = ACipherCharacter::StaticClass();
}

FName ACipherGameMode::RoomIdFromLevel(const UWorld* World)
{
	if (!World) return NAME_None;
	FString Map = World->GetMapName();
	Map.RemoveFromStart(World->StreamingLevelsPrefix); // strip PIE "UEDPIE_0_" etc.
	Map.RemoveFromStart(TEXT("L_"));
	return FName(*Map.ToLower());
}

void ACipherGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (UGameInstance* GI = GetGameInstance())
	{
		if (UCipherProgress* P = GI->GetSubsystem<UCipherProgress>())
		{
			P->OnRoomSolved.AddDynamic(this, &ACipherGameMode::HandleRoomSolved);
			P->ConfigureRoom(ClueTable, RoomTable, RoomIdFromLevel(GetWorld()));
		}
	}
}

void ACipherGameMode::HandleRoomSolved(FName RoomId)
{
	UGameInstance* GI = GetGameInstance();
	UCipherProgress* P = GI ? GI->GetSubsystem<UCipherProgress>() : nullptr;
	if (!P) return;

	FCipherRoomRow Room;
	P->GetRoomRow(Room);
	// Let Blueprint play the door-open + corridor walk, then travel / show reveal.
	OnRoomSolvedCinematic(Room.NextLevel, Room.bIsFinal);
}

void ACipherGameMode::TravelToNextRoom(FName NextLevel)
{
	if (NextLevel != NAME_None)
	{
		UGameplayStatics::OpenLevel(this, NextLevel);
	}
}
