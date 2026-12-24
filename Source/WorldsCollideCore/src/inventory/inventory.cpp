#include "inventory.hpp"

#include <algorithm>
#include <utility>

bool inventory::IsValidSlot(int slot) noexcept
{
    return slot >= 0 && slot < SLOT_COUNT;
}

bool inventory::CanHold(int slot, const item &i) noexcept
{
    const bool isArmorSlot = slot >= FIRST_ARMOR_SLOT && slot < FIRST_ARMOR_SLOT + MAX_ARMOR_SLOTS;
    if (!isArmorSlot) return true;
    return i.FitsArmorSlot(static_cast<ArmorPiece>(slot - FIRST_ARMOR_SLOT));
}

void inventory::TopUp(int slot, item &i) noexcept
{
    item *target = slots[slot].get();
    if (!target || target == &i || target->id != i.id) return;

    const int moved = std::min(i.count, target->maxStack - target->count);
    target->count += moved;
    i.count -= moved;
}

item *inventory::GetItemByslot(int slot) const noexcept
{
    return IsValidSlot(slot) ? slots[slot].get() : nullptr;
}

bool inventory::MoveItem(int to, int from) noexcept
{
    if (!IsValidSlot(to) || !IsValidSlot(from) || !slots[from]) return false;
    if (to == from) return true;
    if (!CanHold(to, *slots[from])) return false;
    if (slots[to] && !CanHold(from, *slots[to])) return false; // the swapped-out item

    item *target = slots[to].get();
    if (target && target->id == slots[from]->id && target->count < target->maxStack)
    {
        TopUp(to, *slots[from]);
        if (slots[from]->count == 0) slots[from].reset();
        return true;
    }

    slots[to].swap(slots[from]);
    return true;
}

bool inventory::GainItem(int to, std::unique_ptr<item> &&i) noexcept
{
    if (!i || !IsValidSlot(to) || slots[to] || !CanHold(to, *i)) return false;

    slots[to] = std::move(i);
    return true;
}

bool inventory::AddItem(std::unique_ptr<item> &&i) noexcept
{
    if (!i) return false;

    auto topUpRange = [&](int first, int size) {
        for (int slot = first; slot < first + size && i->count > 0; slot++) TopUp(slot, *i);
    };
    topUpRange(FIRST_HOTBAR_SLOT, MAX_HOTBAR_SLOTS);
    topUpRange(FIRST_INVENTORY_SLOT, MAX_INVENTORY_SLOTS);
    topUpRange(OFFHAND_SLOT, MAX_OFFHAND_SLOTS);
    if (i->count == 0)
    {
        i.reset();
        return true;
    }

    for (int slot = FIRST_HOTBAR_SLOT; slot < FIRST_HOTBAR_SLOT + MAX_HOTBAR_SLOTS; slot++)
        if (GainItem(slot, std::move(i))) return true;

    for (int slot = FIRST_INVENTORY_SLOT; slot < FIRST_INVENTORY_SLOT + MAX_INVENTORY_SLOTS; slot++)
        if (GainItem(slot, std::move(i))) return true;

    return false;
}

bool inventory::SplitStack(int to, int from, int amount) noexcept
{
    if (!IsValidSlot(to) || !IsValidSlot(from) || to == from || !slots[from]) return false;

    item &source = *slots[from];
    if (amount <= 0 || amount >= source.count || !CanHold(to, source)) return false;

    if (item *target = slots[to].get())
    {
        if (target->id != source.id || target->maxStack - target->count < amount) return false;
        target->count += amount;
    }
    else
    {
        try { slots[to] = source.Clone(); } catch (...) { return false; }
        if (!slots[to]) return false;
        slots[to]->count = amount;
    }

    source.count -= amount;
    return true;
}

bool inventory::Consume(int slot, int amount) noexcept
{
    item *i = GetItemByslot(slot);
    if (!i || amount <= 0 || amount > i->count) return false;

    i->count -= amount;
    if (i->count == 0) slots[slot].reset();
    return true;
}

std::unique_ptr<item> inventory::TakeItem(int slot) noexcept
{
    if (!IsValidSlot(slot)) return nullptr;
    return std::move(slots[slot]);
}
