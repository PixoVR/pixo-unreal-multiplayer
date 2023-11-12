
#pragma once

#include "CoreMinimal.h"
#include "UObject/ObjectMacros.h"
#include "PixoMultiplayerTypes.generated.h"

UDELEGATE(BlueprintCallable)
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FFindSessionsComplete, bool, Success, bool, bAutoJoining);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FJoinSessionComplete, FName, SessionName, bool, Success);