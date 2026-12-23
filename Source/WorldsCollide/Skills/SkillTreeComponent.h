#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WorldsCollideCore.h"
#include "SkillTreeComponent.generated.h"

/** Unreal-facing copy of the core's Stat_e. Keep the order identical. */
UENUM(BlueprintType)
enum class ESkillStat : uint8
{
	Strength,
	Damage,
	CriticalDamage,
	CriticalChance,
	Mana,
	Health,
	Defence,
	Posture
};

/** Wraps the core library's skill tree so Unreal actors and Blueprints can use it. */
UCLASS(ClassGroup = (WorldsCollide), meta = (BlueprintSpawnableComponent))
class WORLDSCOLLIDE_API USkillTreeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Skills")
	bool GainSkill(const FString& SkillName);

	/** Returns the number of points refunded. */
	UFUNCTION(BlueprintCallable, Category = "Skills")
	int32 RefundSkill(const FString& SkillName);

	UFUNCTION(BlueprintPure, Category = "Skills")
	TMap<ESkillStat, float> GetBonuses() const;

	virtual void BeginDestroy() override;

private:
	/** Creates the tree on first use; null if the core library is unavailable. */
	wc_tree* GetTree() const;

	mutable wc_tree* Tree = nullptr;
};
