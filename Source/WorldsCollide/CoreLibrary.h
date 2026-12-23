#pragma once

#include "CoreMinimal.h"
#include "WorldsCollideCore.h"

/** Functions loaded from the WorldsCollide.Core library. */
struct FCoreLibrary
{
	decltype(&wc_core_api_version) ApiVersion = nullptr;
	decltype(&wc_tree_create) TreeCreate = nullptr;
	decltype(&wc_tree_destroy) TreeDestroy = nullptr;
	decltype(&wc_tree_gain_skill) GainSkill = nullptr;
	decltype(&wc_tree_refund_skill) RefundSkill = nullptr;
	decltype(&wc_tree_get_bonuses) GetBonuses = nullptr;

	/** Loads on first use. Returns null (and logs why) if the library cannot be used. */
	static const FCoreLibrary* Get();
};
