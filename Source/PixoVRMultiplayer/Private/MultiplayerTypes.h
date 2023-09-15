// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MultiplayerTypes.generated.h"


USTRUCT()
struct FMatchDetails
{
    // "matchDetails":{"IPAddress":"35.193.215.56","Port":"7020","SessionName":"","SessionID":"",
    //                  "MapName":"","OwningUserName":"","OrgId":20,"ModuleVersion":"","ModuleID":17}
    GENERATED_BODY();

    UPROPERTY();
    FString IPAddress;

    UPROPERTY();
    FString Port;

    UPROPERTY();
    FString SessionName;

    UPROPERTY();
    FString SessionID;

    UPROPERTY();
    FString MapName;

    UPROPERTY();
    FString OwningUserName;

    UPROPERTY();
    FString OrgId;

    UPROPERTY();
    FString ModuleVersion;

    UPROPERTY();
    int ModuleId;

    FMatchDetails() :
        IPAddress(""),
        Port(""),
        SessionName(""),
        SessionID(""),
        MapName(""),
        OwningUserName(""),
        OrgId(""),
        ModuleVersion(""),
        ModuleId(-1)
    {
    }
};