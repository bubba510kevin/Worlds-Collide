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

	decltype(&wc_item_register) ItemRegister = nullptr;
	decltype(&wc_player_create) PlayerCreate = nullptr;
	decltype(&wc_player_destroy) PlayerDestroy = nullptr;
	decltype(&wc_inventory_add) InventoryAdd = nullptr;
	decltype(&wc_inventory_get) InventoryGet = nullptr;
	decltype(&wc_inventory_move) InventoryMove = nullptr;
	decltype(&wc_inventory_split) InventorySplit = nullptr;
	decltype(&wc_inventory_consume) InventoryConsume = nullptr;
	decltype(&wc_inventory_remove) InventoryRemove = nullptr;

	/** Loads on first use. Returns null (and logs why) if the library cannot be used. */
	static const FCoreLibrary* Get();
};
