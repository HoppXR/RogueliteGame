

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

void UCustomGameInstance::Init()
{
	Super::Init();
	SetUpDataBaseAssets();
}

void UCustomGameInstance::SetUpDataBaseAssets()
{
	for (auto WeaponDataAsset : WeaponDataAssetsToAdd)
	{
		if (WeaponDataAssetsToAdd.Num() == 0)
		{
			GEngine -> AddOnScreenDebugMessage(-1,100.0f,FColor::Black, "No Data Assets added check BP_CustomGameInstance");
			return;
		}
		if (!WeaponsDataBase.Contains(WeaponDataAsset->IndexVal))
		{
			WeaponsDataBase.Add(WeaponDataAsset->IndexVal,WeaponDataAsset);
			
			GEngine -> AddOnScreenDebugMessage(-1,100.0f,FColor::Green, FString::Printf(TEXT("Added %s"), 
				*WeaponsDataBase[WeaponDataAsset->IndexVal]->GetFName().ToString()));
		}
		else
		{
			GEngine -> AddOnScreenDebugMessage(-1,100.0f,FColor::Red, FString::Printf(TEXT("The following 2 DataAsset have the same value %s  %s"), 
					*WeaponDataAsset->GetFName().ToString(), *WeaponsDataBase[WeaponDataAsset->IndexVal]->GetFName().ToString()));
		}
	}
	
	
}




