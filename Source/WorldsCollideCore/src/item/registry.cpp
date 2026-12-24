#include "registry.hpp"

#include <utility>

bool ItemRegistry::IsValidId(std::string_view id) noexcept
{
    if (id.size() > MAX_ID_LENGTH) return false;

    const auto colon = id.find(':');
    if (colon == std::string_view::npos || colon == 0 || colon + 1 == id.size()) return false;

    for (std::size_t n = 0; n < id.size(); n++)
    {
        const char c = id[n];
        const bool allowed = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_';
        if (n != colon && !allowed) return false; // also rejects a second ':'
    }
    return true;
}

bool ItemRegistry::Register(const std::string &id, int maxStack, Factory factory)
{
    if (!IsValidId(id) || maxStack < 1 || !factory) return false;
    return entries.try_emplace(id, Entry{maxStack, std::move(factory)}).second;
}

std::unique_ptr<item> ItemRegistry::Create(const std::string &id, int count) const
{
    const auto found = entries.find(id);
    if (found == entries.end()) return nullptr;

    const Entry &entry = found->second;
    if (count < 1 || count > entry.maxStack) return nullptr;

    std::unique_ptr<item> made = entry.factory(id, entry.maxStack, count);
    if (!made || made->Id() != id || made->MaxStack() != entry.maxStack || made->Count() != count)
        return nullptr;
    return made;
}

std::unique_ptr<item> ItemRegistry::Load(const std::string &id, int count) const
{
    if (Contains(id)) return Create(id, count);
    if (!IsValidId(id) || count < 1) return nullptr;
    return std::make_unique<UnknownItem>(id, count);
}
