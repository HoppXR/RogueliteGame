

#include "CustomGameInstance.h"

#include "RogueliteGame/Weapons/Data/Base/BaseWeaponDataAsset.h"

UCustomGameInstance::UCustomGameInstance() 
{
	CustomGameInstance = this;
}

UCustomGameInstance* UCustomGameInstance::GetCustomGameInstance()
{
	return CustomGameInstance;
}

APlayerCharacterBase* UCustomGameInstance::GetMainPlayer()
{
	return CustomGameInstance -> MainPlayer;
}

void UCustomGameInstance::SetMainPlayer(APlayerCharacterBase* TargetCharacter)
{
	MainPlayer = TargetCharacter;
}






