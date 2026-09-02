#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "BTD_IsWithinIdealRange.generated.h"

UCLASS()
class ROGUELITEGAME_API UBTD_IsWithinIdealRange : public UBTDecorator
{
	GENERATED_BODY()
	
public:
	UBTD_IsWithinIdealRange();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FBlackboardKeySelector IdealRange;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FBlackboardKeySelector AttackTarget;
	
protected:
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
	
private:
	float ErrorMargin = 50.f;
};
