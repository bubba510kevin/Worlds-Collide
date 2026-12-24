#pragma once

#include "item.hpp"

/** An item that is only an ID and a max stack: materials, ammo, placeholders. */
class BasicItem : public item
{
public:
    using item::item;
    void Use(PlayerNS::Player &) override {}
    std::unique_ptr<item> Clone() const override { return std::make_unique<BasicItem>(*this); }
};
