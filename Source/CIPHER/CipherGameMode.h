// Copyright CIPHER. One GameMode drives every room; the RoomId is derived from the
// level name (L_Airlock -> "airlock"), so you don't need a GameMode per room.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CipherGameMode.generated.h"

class UDataTable;

UCLASS()
class CIPHER_API ACipherGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ACipherGameMode();

	// Authored content (assign the imported CSV DataTables in the GameMode Blueprint).
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cipher")
	TObjectPtr<UDataTable> ClueTable;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cipher")
	TObjectPtr<UDataTable> RoomTable;

	// Play the corridor cutscene, then call TravelToNextRoom / ShowReveal from BP.
	UFUNCTION(BlueprintImplementableEvent, Category = "Cipher")
	void OnRoomSolvedCinematic(FName NextLevel, bool bIsFinal);

	UFUNCTION(BlueprintCallable, Category = "Cipher") void TravelToNextRoom(FName NextLevel);

protected:
	virtual void BeginPlay() override;

	UFUNCTION() void HandleRoomSolved(FName RoomId);

	// "L_Airlock" -> "airlock"
	static FName RoomIdFromLevel(const UWorld* World);
};
