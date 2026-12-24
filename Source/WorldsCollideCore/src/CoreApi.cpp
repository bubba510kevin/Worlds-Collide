#include "WorldsCollideCore.h"
#include "SkillTree/SkillTree.hpp"
#include "item/basic_item.hpp"
#include "item/registry.hpp"
#include "player/Player.hpp"

#include <algorithm>
#include <cstring>

static_assert(SkillTree::Posture + 1 == WC_STAT_COUNT, "WC_STAT_COUNT must match Stat_e");

struct wc_tree
{
    SkillTree::Tree tree{nullptr}; // empty until Tree(void*) loads save data
};

static_assert(inventory::SLOT_COUNT == WC_INVENTORY_SLOT_COUNT, "slot counts must match");
static_assert(ItemRegistry::MAX_ID_LENGTH + 1 == WC_ITEM_ID_CAPACITY, "ID sizes must match");

struct wc_player
{
    PlayerNS::Player player;
};

namespace
{
    ItemRegistry &Registry()
    {
        static ItemRegistry registry;
        return registry;
    }
}

// No C++ exception may cross the C boundary.
extern "C"
{
    int32_t wc_core_api_version(void) { return WC_CORE_API_VERSION; }

    wc_tree *wc_tree_create(void)
    {
        try { return new wc_tree(); } catch (...) { return nullptr; }
    }

    void wc_tree_destroy(wc_tree *tree) { delete tree; }

    int32_t wc_tree_gain_skill(wc_tree *tree, const char *name)
    {
        if (!tree || !name) return 0;
        try { return tree->tree.GainSkill(name) ? 1 : 0; } catch (...) { return 0; }
    }

    int32_t wc_tree_refund_skill(wc_tree *tree, const char *name)
    {
        if (!tree || !name) return 0;
        try { return tree->tree.RefundSkill(name); } catch (...) { return 0; }
    }

    void wc_tree_get_bonuses(const wc_tree *tree, float values[WC_STAT_COUNT], uint8_t present[WC_STAT_COUNT])
    {
        for (int i = 0; i < WC_STAT_COUNT; i++) { values[i] = 0.0f; present[i] = 0; }
        if (!tree) return;
        try
        {
            for (const auto &[stat, value] : tree->tree.GetBonuses())
            {
                values[stat] = value;
                present[stat] = 1;
            }
        }
        catch (...) {}
    }

    int32_t wc_item_register(const char *id, int32_t max_stack)
    {
        if (!id) return 0;
        try
        {
            if (Registry().Contains(id)) return Registry().MaxStack(id) == max_stack ? 1 : 0;
            return Registry().Register<BasicItem>(id, max_stack) ? 1 : 0;
        }
        catch (...) { return 0; }
    }

    wc_player *wc_player_create(void)
    {
        try { return new wc_player(); } catch (...) { return nullptr; }
    }

    void wc_player_destroy(wc_player *player) { delete player; }

    int32_t wc_inventory_add(wc_player *player, const char *id, int32_t count)
    {
        if (!player || !id) return 0;
        int32_t added = 0;
        try
        {
            const int32_t maxStack = Registry().MaxStack(id);
            while (maxStack > 0 && added < count)
            {
                const int32_t chunk = std::min(count - added, maxStack);
                std::unique_ptr<item> stack = Registry().Create(id, chunk);
                if (!stack) break;
                if (!player->player.GetInventory().AddItem(std::move(stack)))
                    return added + chunk - stack->Count(); // full
                added += chunk;
            }
        }
        catch (...) {}
        return added;
    }

    int32_t wc_inventory_get(wc_player *player, int32_t slot, char id[WC_ITEM_ID_CAPACITY], int32_t *count)
    {
        if (id) id[0] = '\0';
        if (count) *count = 0;
        if (!player || !id || !count) return 0;

        const item *found = player->player.GetInventory().GetItemByslot(slot);
        if (!found || found->Id().size() >= WC_ITEM_ID_CAPACITY) return 0;

        std::memcpy(id, found->Id().c_str(), found->Id().size() + 1);
        *count = found->Count();
        return 1;
    }

    int32_t wc_inventory_move(wc_player *player, int32_t to, int32_t from)
    {
        return player && player->player.GetInventory().MoveItem(to, from) ? 1 : 0;
    }

    int32_t wc_inventory_split(wc_player *player, int32_t to, int32_t from, int32_t amount)
    {
        return player && player->player.GetInventory().SplitStack(to, from, amount) ? 1 : 0;
    }

    int32_t wc_inventory_consume(wc_player *player, int32_t slot, int32_t amount)
    {
        return player && player->player.GetInventory().Consume(slot, amount) ? 1 : 0;
    }

    int32_t wc_inventory_remove(wc_player *player, int32_t slot)
    {
        return player && player->player.GetInventory().TakeItem(slot) ? 1 : 0;
    }
}
