#include "CustomGameInstance.h"

#include "Kismet/GameplayStatics.h"
#include "UpgradeSystem/UpgradeSystemManager.h"

UCustomGameInstance::UCustomGameInstance() 
{
	CustomGameInstance = this;
}

AUpgradeSystemManager* UCustomGameInstance::GetUpgradeSystemManager()
{
	return Cast<AUpgradeSystemManager>(UGameplayStatics::GetActorOfClass(CustomGameInstance, AUpgradeSystemManager :: StaticClass()));
}

UCustomGameInstance* UCustomGameInstance::GetCustomGameInstance()
{
	return CustomGameInstance;
}

AObjectPoolManager* UCustomGameInstance::GetPoolManager()
{
	return Cast<AObjectPoolManager>(UGameplayStatics::GetActorOfClass(CustomGameInstance, AObjectPoolManager :: StaticClass()));
}

APlayerCharacterBase* UCustomGameInstance::GetMainPlayer()
{
	return CustomGameInstance->MainPlayer;
}

void UCustomGameInstance::SetMainPlayer(APlayerCharacterBase* TargetCharacter)
{
	MainPlayer = TargetCharacter;
}