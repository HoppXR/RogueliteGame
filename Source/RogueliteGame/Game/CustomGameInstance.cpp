#include "CustomGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "RogueliteGame/GameplayAbilitySystem/Characters/PlayerCharacterBase.h"
#include "UpgradeSystem/UpgradeSystemManager.h"

UCustomGameInstance::UCustomGameInstance() 
{
	CustomGameInstance = this;
}

void UCustomGameInstance::Init()
{
	Super::Init();
	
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
	return CustomGameInstance->MainPlayer -> ObjectPoolManagerRef; 
}

APlayerCharacterBase* UCustomGameInstance::GetMainPlayer()
{
	return CustomGameInstance->MainPlayer;
}

void UCustomGameInstance::SetMainPlayer(APlayerCharacterBase* TargetCharacter)
{
	MainPlayer = TargetCharacter;
}


