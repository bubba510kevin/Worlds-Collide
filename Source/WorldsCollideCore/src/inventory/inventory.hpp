#pragma once
#include "../item/item.hpp"

#include <array>
#include <memory>

#define MAX_HOTBAR_SLOTS 9
#define MAX_INVENTORY_SLOTS 27
#define MAX_ARMOR_SLOTS 4
#define MAX_OFFHAND_SLOTS 1

/**
 * Slot numbers:
 *   0 - 26  main inventory
 *  27 - 30  armor (helmet, chest, legs, boots)
 *  31 - 39  hotbar
 *       40  offhand
 *
 * The inventory owns every item in it. An item is destroyed with the inventory
 * unless TakeItem() removes it first.
 */
class inventory
{
public:
    static constexpr int FIRST_INVENTORY_SLOT = 0;
    static constexpr int FIRST_ARMOR_SLOT = FIRST_INVENTORY_SLOT + MAX_INVENTORY_SLOTS;
    static constexpr int FIRST_HOTBAR_SLOT = FIRST_ARMOR_SLOT + MAX_ARMOR_SLOTS;
    static constexpr int OFFHAND_SLOT = FIRST_HOTBAR_SLOT + MAX_HOTBAR_SLOTS;
    static constexpr int SLOT_COUNT = OFFHAND_SLOT + MAX_OFFHAND_SLOTS;

    /** nullptr if the slot is empty or does not exist. The inventory keeps ownership. */
    item *GetItemByslot(int slot) const noexcept;

    /**
     * Moves the stack in `from` to `to`. If `to` holds the same ID and has room,
     * merges as many as fit and leaves the rest in `from`; otherwise swaps.
     * Returns false and changes nothing if a slot does not exist, `from` is empty,
     * or either item is not allowed in the slot it would end up in.
     */
    bool MoveItem(int to, int from) noexcept;

    /**
     * Moves `amount` items from `from` into `to`, which must be empty or hold the
     * same ID with room for all of them. `amount` must be less than the stack in
     * `from` (use MoveItem for the whole stack). All or nothing.
     */
    bool SplitStack(int to, int from, int amount) noexcept;

    /** Destroys `amount` items (ammo, food). Fails if the stack has fewer. */
    bool Consume(int slot, int amount = 1) noexcept;

    /**
     * Puts a new stack in an empty slot. `i` is taken only on success;
     * on failure the caller still owns it.
     */
    bool GainItem(int to, std::unique_ptr<item> &&i) noexcept;

    /**
     * Picks a stack up. Tops up matching stacks first (hotbar, main inventory,
     * offhand), then uses the first empty hotbar or main inventory slot.
     * Returns true if all of it was taken, leaving `i` null. Otherwise the
     * caller still owns `i`, which holds whatever did not fit.
     */
    bool AddItem(std::unique_ptr<item> &&i) noexcept;

    /** Removes a whole stack and hands ownership to the caller (drop, trade). */
    std::unique_ptr<item> TakeItem(int slot) noexcept;

private:
    static bool IsValidSlot(int slot) noexcept;
    static bool CanHold(int slot, const item &i) noexcept;
    /** Moves as many as fit from `i` onto the same ID in `slot`. */
    void TopUp(int slot, item &i) noexcept;

    std::array<std::unique_ptr<item>, SLOT_COUNT> slots;
};
