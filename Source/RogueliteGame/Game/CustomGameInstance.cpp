#include "CustomGameInstance.h"

#include "Kismet/GameplayStatics.h"

UCustomGameInstance::UCustomGameInstance() 
{
	CustomGameInstance = this;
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