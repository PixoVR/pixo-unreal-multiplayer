// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AgonesComponent.h"
#include "MultiplayerManagerComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PIXOVRMULTIPLAYER_API UMultiplayerManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMultiplayerManagerComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UAgonesComponent* AgonesSDK;
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameServerDelegate GameServerDelegate;

	UPROPERTY(BlueprintReadOnly)
	bool bWasMetaDataSet;

	UFUNCTION(BlueprintCallable, Category = "Multiplayer | Manager")
	virtual void OnGameServerChanged(const FGameServerResponse& Response);

	UFUNCTION(BlueprintCallable, Category = "Multiplayer | Manager")
	virtual void OnSessionCreated(FName SessionName, bool bSuccessful);

	UFUNCTION(BlueprintCallable, Category = "Multiplayer | Manager")
	void SetUserInfo(FString InUserName, int InUserOrgId);

	UFUNCTION(BlueprintCallable, Category = "Multiplayer | Manager")
	void SetModuleInfo(int InModuleId, FString InModuleVersion);

	UFUNCTION(BlueprintCallable, Category = "Multiplayer | Manager")
	bool FindSessions(float InTimeoutInSeconds = 120.f, int InOrgId = -1, int InModuleId = -1, FString InUserName = "", FString InModuleVersion = "");

	UFUNCTION(Category = "Multiplayer | Manager")
	void OnSetLabelSuccess(const FEmptyResponse& Response);

	UFUNCTION(Category = "Multiplayer | Manager")
	void OnSetLabelFail(const FAgonesError& Error);
};
