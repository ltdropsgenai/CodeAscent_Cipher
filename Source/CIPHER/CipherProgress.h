// Copyright CIPHER. Cross-room progression: breadcrumb reveal, collected fragments,
// anagram check, Decrypts economy, and save/load. Lives on the GameInstance so it
// survives room-to-room level travel.
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "CipherTypes.h"
#include "CipherProgress.generated.h"

class UDataTable;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnClueChanged, FName, ClueId);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFragmentsChanged, const FString&, AvailableLetters);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRoomSolved, FName, RoomId);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDecryptsChanged, int32, Decrypts);

UCLASS()
class CIPHER_API UCipherProgress : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	// Called by the GameMode with the authored DataTables for the active room.
	UFUNCTION(BlueprintCallable, Category = "Cipher")
	void ConfigureRoom(UDataTable* InClueTable, UDataTable* InRoomTable, FName InRoomId);

	// --- Breadcrumb ---
	UFUNCTION(BlueprintCallable, Category = "Cipher") bool IsRevealed(FName ClueId) const;
	UFUNCTION(BlueprintCallable, Category = "Cipher") bool IsSolved(FName ClueId) const;
	UFUNCTION(BlueprintCallable, Category = "Cipher") void RevealClue(FName ClueId);

	// Examine a clue: collect its fragment and surface the clue it points to.
	UFUNCTION(BlueprintCallable, Category = "Cipher") void SolveClue(FName ClueId);

	// The multiset of letters gathered so far (order-independent; the player arranges).
	UFUNCTION(BlueprintCallable, Category = "Cipher") FString GetAvailableLetters() const;

	// --- Door / anagram ---
	// True when the arranged string equals the room's password.
	UFUNCTION(BlueprintCallable, Category = "Cipher") bool CheckPassword(const FString& Attempt) const;
	// True when the gathered letters even contain enough to form the password.
	UFUNCTION(BlueprintCallable, Category = "Cipher") bool HasLettersForPassword() const;
	UFUNCTION(BlueprintCallable, Category = "Cipher") FString GetPassword() const;

	// Marks the room solved and broadcasts (drives the door-open + travel).
	UFUNCTION(BlueprintCallable, Category = "Cipher") void SolveRoom();

	// --- Decrypts (hint economy) ---
	UFUNCTION(BlueprintCallable, Category = "Cipher") int32 GetDecrypts() const { return Decrypts; }
	UFUNCTION(BlueprintCallable, Category = "Cipher") bool SpendDecrypts(int32 Amount);
	UFUNCTION(BlueprintCallable, Category = "Cipher") void GrantDecrypts(int32 Amount);
	// Reveal the next unrevealed clue in the chain (costs 1). Returns its id or None.
	UFUNCTION(BlueprintCallable, Category = "Cipher") FName DecryptSweep();

	// --- Lookups ---
	UFUNCTION(BlueprintCallable, Category = "Cipher") bool GetClueRow(FName ClueId, FCipherClueRow& OutRow) const;
	UFUNCTION(BlueprintCallable, Category = "Cipher") bool GetRoomRow(FCipherRoomRow& OutRow) const;
	UFUNCTION(BlueprintCallable, Category = "Cipher") FName GetAnchorClueId() const;

	// --- Save / load ---
	UFUNCTION(BlueprintCallable, Category = "Cipher") void SaveGame();
	UFUNCTION(BlueprintCallable, Category = "Cipher") void LoadGame();

	// Events for the HUD / widgets.
	UPROPERTY(BlueprintAssignable, Category = "Cipher") FOnClueChanged OnClueRevealed;
	UPROPERTY(BlueprintAssignable, Category = "Cipher") FOnClueChanged OnClueSolved;
	UPROPERTY(BlueprintAssignable, Category = "Cipher") FOnFragmentsChanged OnFragmentsChanged;
	UPROPERTY(BlueprintAssignable, Category = "Cipher") FOnRoomSolved OnRoomSolved;
	UPROPERTY(BlueprintAssignable, Category = "Cipher") FOnDecryptsChanged OnDecryptsChanged;

private:
	UPROPERTY() TObjectPtr<UDataTable> ClueTable = nullptr;
	UPROPERTY() TObjectPtr<UDataTable> RoomTable = nullptr;

	UPROPERTY() FName RoomId = NAME_None;
	UPROPERTY() TSet<FName> Revealed;
	UPROPERTY() TSet<FName> Solved;
	UPROPERTY() int32 Decrypts = 3;

	static FString SortLetters(const FString& In);
};
