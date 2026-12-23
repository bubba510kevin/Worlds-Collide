#include "WorldsCollideCore.h"
#include "SkillTree/SkillTree.hpp"

static_assert(SkillTree::Posture + 1 == WC_STAT_COUNT, "WC_STAT_COUNT must match Stat_e");

struct wc_tree
{
    SkillTree::Tree tree{nullptr}; // empty until Tree(void*) loads save data
};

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
}
