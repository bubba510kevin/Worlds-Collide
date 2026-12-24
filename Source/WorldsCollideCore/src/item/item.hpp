#pragma once

#include <algorithm>
#include <memory>
#include <string>
#include <utility>

namespace PlayerNS { class Player; } // forward declaration avoids an include cycle

/** Order matches the armor slots in the inventory. */
enum class ArmorPiece { Helmet, Chest, Legs, Boots };

/**
 * One stack of items.
 *
 * Items with the same ID are treated as identical and can be merged, so anything
 * with its own state (durability, enchantments) must use a max stack of 1.
 */
class item
{
public:
    /**
     * id should be unique across worlds, e.g. "base:arrow".
     * maxStack is raised to at least 1; count is clamped to 1..maxStack.
     */
    item(std::string id, int maxStack, int count = 1)
        : id(std::move(id)), maxStack(std::max(maxStack, 1)), count(std::clamp(count, 1, this->maxStack)) {}
    virtual ~item() = default;

    const std::string &Id() const noexcept { return id; }
    int Count() const noexcept { return count; }
    int MaxStack() const noexcept { return maxStack; }

    /**
     * will have to raytrace for target
     * the PlayerNS::Player &Player is a ref to the mc
     */
    virtual void Use(PlayerNS::Player &Player) = 0;
    /** A copy of this item, used to split a stack. */
    virtual std::unique_ptr<item> Clone() const = 0;
    /** Armor overrides this to say which armor slot it goes in. */
    virtual bool FitsArmorSlot(ArmorPiece) const noexcept { return false; }

private:
    friend class inventory; // only the inventory changes counts

    const std::string id;
    const int maxStack;
    int count;
};
