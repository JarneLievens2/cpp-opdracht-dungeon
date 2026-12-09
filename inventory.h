#ifndef INVENTORY_H
#define INVENTORY_H

#include "item.h"

#include <vector>
#include <memory>
#include <cstddef>

class Inventory
{
public:
    explicit Inventory(std::size_t maxSlots = 20);

    bool addItem(std::unique_ptr<Item>& item);
    std::unique_ptr<Item> takeItem(std::size_t index);

    Item* getItem(std::size_t index);
    const Item* getItem(std::size_t index) const;

    bool hasFreeSlot() const;
    std::size_t getItemCount() const;
    std::size_t getMaxSlots() const;

private:
    // Vereiste 6: 6. useful and correct object composition (explain why)
    // Inventory bezit de opgeslagen items. Wanneer Inventory wordt
    // vernietigd, worden de bijbehorende items automatisch verwijderd.

    std::vector<std::unique_ptr<Item>> items;
    std::size_t maxSlots;
};

#endif // INVENTORY_H