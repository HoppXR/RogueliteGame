#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "BTD_IsWithinIdealRange.generated.h"

struct FPathFollowingResult;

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
	
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
	
private:
	float ErrorMargin = 100.f;
};
