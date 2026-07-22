// Copyright CIPHER. Persisted progression.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "CipherSaveGame.generated.h"

UCLASS()
class CIPHER_API UCipherSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY() FName RoomId = NAME_None;
	UPROPERTY() TArray<FName> Revealed;
	UPROPERTY() TArray<FName> Solved;
	UPROPERTY() int32 Decrypts = 3;
};
