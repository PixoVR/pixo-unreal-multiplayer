// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "PixoMultiplayerTypes.h"
#include "PixoMultiplayerFunctionLibrary.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class PIXOVRMULTIPLAYER_API UPixoMultiplayerFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:

	UPixoMultiplayerFunctionLibrary();

public:

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Multiplayer", meta = (WorldContext = WorldContextObject))
	static bool FindSessions(UObject* WorldContextObject, float InTimeoutInSeconds = 120.f, bool bAutoJoinSession = true);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Multiplayer")
	static bool JoinFirstSession();

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Multiplayer")
	static void DestroySession();

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Multiplayer")
	static FString GetNetworkVersion();
};
