#include "CustomGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "ObjectPool/ObjectPoolManager.h"
#include "UpgradeSystem/UpgradeSystemManager.h"

UCustomGameInstance::UCustomGameInstance() 
{
	CustomGameInstance = this;
}

void UCustomGameInstance::Init()
{
	Super::Init();
	FActorSpawnParameters SpawnParams;
	ObjectPoolManagerRef = Cast<AObjectPoolManager>(GetWorld()->SpawnActor<AObjectPoolManager>(ObjectPoolManagerClass, SpawnParams));  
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
	return CustomGameInstance->ObjectPoolManagerRef; 
}

APlayerCharacterBase* UCustomGameInstance::GetMainPlayer()
{
	return CustomGameInstance->MainPlayer;
}

void UCustomGameInstance::SetMainPlayer(APlayerCharacterBase* TargetCharacter)
{
	MainPlayer = TargetCharacter;
}


