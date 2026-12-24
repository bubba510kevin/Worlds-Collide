#pragma once

#include "item.hpp"

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <string_view>

/**
 * Stands in for an item whose ID nothing has registered, usually because its mod
 * is missing. It keeps the ID and count so the next save does not lose them.
 */
class UnknownItem : public item
{
public:
    UnknownItem(std::string id, int count) : item(std::move(id), count, count) {}
    void Use(PlayerNS::Player &) override {}
    std::unique_ptr<item> Clone() const override { return std::make_unique<UnknownItem>(*this); }
};

/**
 * Turns an item ID back into an item. Register everything at startup; it is not
 * safe to register while another thread is creating items.
 *
 * A library that registers items must stay loaded while the registry or any of
 * its items exist.
 */
class ItemRegistry
{
public:
    /** Must build an item with exactly the id, maxStack and count it is given. */
    using Factory = std::function<std::unique_ptr<item>(const std::string &id, int maxStack, int count)>;

    /**
     * False if the ID is malformed or already taken, maxStack is below 1,
     * or factory is empty. The first registration of an ID wins.
     */
    bool Register(const std::string &id, int maxStack, Factory factory);

    /** For an item class with a (std::string id, int maxStack, int count) constructor. */
    template <class T>
    bool Register(const std::string &id, int maxStack)
    {
        return Register(id, maxStack, [](const std::string &i, int max, int count) -> std::unique_ptr<item> {
            return std::make_unique<T>(i, max, count);
        });
    }

    bool Contains(const std::string &id) const { return entries.contains(id); }
    /** The registered max stack, or 0 if the ID is unknown. */
    int MaxStack(const std::string &id) const
    {
        const auto found = entries.find(id);
        return found == entries.end() ? 0 : found->second.maxStack;
    }

    static constexpr std::size_t MAX_ID_LENGTH = 127;

    /**
     * A new stack, for gameplay (loot, crafting, commands). nullptr if the ID is
     * unknown, count is outside 1..maxStack, or the factory broke its contract.
     */
    std::unique_ptr<item> Create(const std::string &id, int count = 1) const;

    /**
     * A saved stack. Gives an UnknownItem if the ID is not registered. nullptr
     * only if the saved data is bad or the factory broke its contract.
     * A count above the current maxStack is also refused rather than cut down.
     */
    std::unique_ptr<item> Load(const std::string &id, int count) const;

    /**
     * "namespace:name", each part one or more of a-z, 0-9 and _,
     * at most MAX_ID_LENGTH characters in all. */
    static bool IsValidId(std::string_view id) noexcept;

private:
    struct Entry
    {
        int maxStack;
        Factory factory;
    };

    std::map<std::string, Entry> entries;
};
