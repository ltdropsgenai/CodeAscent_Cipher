// Copyright CIPHER. Shared data types for the clue / room / progression systems.
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "CipherTypes.generated.h"

/**
 * One clue's authored content. Imported from a CSV DataTable so writers (and the
 * EN/ES/FR localization pipeline) can edit text without touching code.
 *
 * Fragments are intentionally NON-consecutive letters of the password and are
 * surfaced in a scrambled order, so the discovery sequence never spells the
 * answer — the player must anagram what they've gathered.
 */
USTRUCT(BlueprintType)
struct FCipherClueRow : public FTableRowBase
{
	GENERATED_BODY()

	// Stable id, e.g. "clipboard". Matches AClueActor::ClueId placed in the level.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Clue")
	FName ClueId;

	// Which room this clue belongs to, e.g. "airlock".
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Clue")
	FName RoomId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Clue")
	FText Title;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Clue", meta = (MultiLine = true))
	FText Body;

	// The letter fragment this clue yields toward the password (e.g. "CN").
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Clue")
	FString Fragment;

	// Breadcrumb: the clue this one points you toward next (NAME_None if terminal).
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Clue")
	FName PointsToId;

	// Decoy clues contribute a fragment that is NOT part of the password.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Clue")
	bool bIsDecoy = false;
};

/** Authored per-room data (password, order, the memory fragment on solve). */
USTRUCT(BlueprintType)
struct FCipherRoomRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Room")
	FName RoomId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Room")
	FText DisplayName;

	// The clue the player notices first (breadcrumb anchor).
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Room")
	FName AnchorClueId;

	// Language-neutral proper-noun callsign, e.g. "FALCON".
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Room")
	FString Password;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Room")
	FText LockHint;

	// Level to open when this room's door is solved (NAME_None => final => reveal).
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Room")
	FName NextLevel;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Room")
	bool bIsFinal = false;
};

UENUM(BlueprintType)
enum class ECipherFocus : uint8
{
	None,
	Clue,
	Door
};
