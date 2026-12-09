#include "inventory.h"

#include <utility>

Inventory::Inventory(std::size_t maxSlots)
    : maxSlots(maxSlots)
{
    items.reserve(maxSlots);
}

bool Inventory::addItem(std::unique_ptr<Item>& item)
{
    if (!item || !hasFreeSlot())
        return false;

    items.push_back(std::move(item));
    return true;
}

std::unique_ptr<Item> Inventory::takeItem(std::size_t index)
{
    if (index >= items.size())
        return nullptr;

    std::unique_ptr<Item> item = std::move(items[index]);

    items.erase(items.begin() + index);

    return item;
}

Item* Inventory::getItem(std::size_t index)
{
    if (index >= items.size())
        return nullptr;

    return items[index].get();
}

const Item* Inventory::getItem(std::size_t index) const
{
    if (index >= items.size())
        return nullptr;

    return items[index].get();
}

bool Inventory::hasFreeSlot() const
{
    return items.size() < maxSlots;
}

std::size_t Inventory::getItemCount() const
{
    return items.size();
}

std::size_t Inventory::getMaxSlots() const
{
    return maxSlots;
}