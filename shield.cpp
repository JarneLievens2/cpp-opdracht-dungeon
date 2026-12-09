#include "shield.h"
#include <algorithm>

Shield::Shield(const QString& name, const QString& description,
               Rarity rarity, Rarity maximumRarity,
               int blockAmount)
    : Item(name, description, rarity, maximumRarity),
    blockAmount(std::max(0, blockAmount))
{
}

ItemType Shield::getItemType() const
{
    return ItemType::Shield;
}

int Shield::getBlockAmount() const
{
    return blockAmount;
}