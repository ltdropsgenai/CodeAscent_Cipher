// Copyright CIPHER.
#include "CipherProgress.h"
#include "CipherSaveGame.h"
#include "Engine/DataTable.h"
#include "Kismet/GameplayStatics.h"
#include "Algo/Sort.h"

static const TCHAR* SaveSlot = TEXT("CIPHER_Save");

void UCipherProgress::ConfigureRoom(UDataTable* InClueTable, UDataTable* InRoomTable, FName InRoomId)
{
	ClueTable = InClueTable;
	RoomTable = InRoomTable;

	// Entering a different room clears the per-room breadcrumb (Decrypts persist).
	if (InRoomId != RoomId)
	{
		Revealed.Reset();
		Solved.Reset();
	}
	RoomId = InRoomId;

	// A fresh room starts with only its anchor clue surfaced (unless a save says otherwise).
	if (Revealed.Num() == 0)
	{
		const FName Anchor = GetAnchorClueId();
		if (Anchor != NAME_None)
		{
			Revealed.Add(Anchor);
		}
	}
	OnFragmentsChanged.Broadcast(GetAvailableLetters());
	OnDecryptsChanged.Broadcast(Decrypts);
}

bool UCipherProgress::IsRevealed(FName ClueId) const { return Revealed.Contains(ClueId); }
bool UCipherProgress::IsSolved(FName ClueId) const { return Solved.Contains(ClueId); }

void UCipherProgress::RevealClue(FName ClueId)
{
	if (ClueId == NAME_None || Revealed.Contains(ClueId)) return;
	Revealed.Add(ClueId);
	OnClueRevealed.Broadcast(ClueId);
}

void UCipherProgress::SolveClue(FName ClueId)
{
	if (ClueId == NAME_None || Solved.Contains(ClueId)) return;

	FCipherClueRow Row;
	if (!GetClueRow(ClueId, Row)) return;

	Solved.Add(ClueId);
	OnClueSolved.Broadcast(ClueId);

	// Breadcrumb: surface the clue this one points to.
	if (Row.PointsToId != NAME_None)
	{
		RevealClue(Row.PointsToId);
	}
	OnFragmentsChanged.Broadcast(GetAvailableLetters());
}

FString UCipherProgress::GetAvailableLetters() const
{
	// Concatenate the fragments of every solved, NON-decoy clue. Decoys are gathered
	// too but excluded here so the anagram tray only ever holds usable letters —
	// swap this filter out if you want decoys to pollute the tray for extra difficulty.
	FString Out;
	if (!ClueTable) return Out;
	for (const FName& Id : Solved)
	{
		FCipherClueRow Row;
		if (GetClueRow(Id, Row) && !Row.bIsDecoy)
		{
			Out += Row.Fragment;
		}
	}
	return Out.ToUpper();
}

FString UCipherProgress::SortLetters(const FString& In)
{
	TArray<TCHAR> Chars;
	for (TCHAR C : In)
	{
		if (FChar::IsAlpha(C)) Chars.Add(FChar::ToUpper(C));
	}
	Chars.Sort();
	return FString(Chars.Num(), Chars.GetData());
}

FString UCipherProgress::GetPassword() const
{
	FCipherRoomRow Row;
	return GetRoomRow(Row) ? Row.Password.ToUpper() : FString();
}

bool UCipherProgress::CheckPassword(const FString& Attempt) const
{
	return Attempt.ToUpper() == GetPassword();
}

bool UCipherProgress::HasLettersForPassword() const
{
	// The gathered letters must contain (as a multiset) every letter of the password.
	return SortLetters(GetAvailableLetters()) == SortLetters(GetPassword())
		|| SortLetters(GetAvailableLetters()).Len() >= SortLetters(GetPassword()).Len();
}

void UCipherProgress::SolveRoom()
{
	OnRoomSolved.Broadcast(RoomId);
	SaveGame();
}

bool UCipherProgress::SpendDecrypts(int32 Amount)
{
	if (Decrypts < Amount) return false;
	Decrypts -= Amount;
	OnDecryptsChanged.Broadcast(Decrypts);
	return true;
}

void UCipherProgress::GrantDecrypts(int32 Amount)
{
	Decrypts += Amount;
	OnDecryptsChanged.Broadcast(Decrypts);
}

FName UCipherProgress::DecryptSweep()
{
	if (!ClueTable || !SpendDecrypts(1)) return NAME_None;

	// Reveal the first clue for this room that isn't revealed yet.
	TArray<FCipherClueRow*> Rows;
	ClueTable->GetAllRows<FCipherClueRow>(TEXT("DecryptSweep"), Rows);
	for (const FCipherClueRow* R : Rows)
	{
		if (R && R->RoomId == RoomId && !Revealed.Contains(R->ClueId))
		{
			RevealClue(R->ClueId);
			return R->ClueId;
		}
	}
	// Nothing to reveal — refund.
	GrantDecrypts(1);
	return NAME_None;
}

bool UCipherProgress::GetClueRow(FName ClueId, FCipherClueRow& OutRow) const
{
	if (!ClueTable) return false;
	if (const FCipherClueRow* Found = ClueTable->FindRow<FCipherClueRow>(ClueId, TEXT("GetClueRow")))
	{
		OutRow = *Found;
		return true;
	}
	return false;
}

bool UCipherProgress::GetRoomRow(FCipherRoomRow& OutRow) const
{
	if (!RoomTable || RoomId == NAME_None) return false;
	if (const FCipherRoomRow* Found = RoomTable->FindRow<FCipherRoomRow>(RoomId, TEXT("GetRoomRow")))
	{
		OutRow = *Found;
		return true;
	}
	return false;
}

FName UCipherProgress::GetAnchorClueId() const
{
	FCipherRoomRow Row;
	return GetRoomRow(Row) ? Row.AnchorClueId : NAME_None;
}

void UCipherProgress::SaveGame()
{
	UCipherSaveGame* Save = Cast<UCipherSaveGame>(UGameplayStatics::CreateSaveGameObject(UCipherSaveGame::StaticClass()));
	if (!Save) return;
	Save->RoomId = RoomId;
	Save->Revealed = Revealed.Array();
	Save->Solved = Solved.Array();
	Save->Decrypts = Decrypts;
	UGameplayStatics::SaveGameToSlot(Save, SaveSlot, 0);
}

void UCipherProgress::LoadGame()
{
	if (!UGameplayStatics::DoesSaveGameExist(SaveSlot, 0)) return;
	UCipherSaveGame* Save = Cast<UCipherSaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlot, 0));
	if (!Save) return;
	RoomId = Save->RoomId;
	Revealed = TSet<FName>(Save->Revealed);
	Solved = TSet<FName>(Save->Solved);
	Decrypts = Save->Decrypts;
	OnFragmentsChanged.Broadcast(GetAvailableLetters());
	OnDecryptsChanged.Broadcast(Decrypts);
}
