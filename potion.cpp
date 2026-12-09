#include "potion.h"
#include "player.h"

#include <algorithm>

Potion::Potion(const QString& name, const QString& description,
               Rarity rarity, Rarity maximumRarity,
               int healingAmount)
    : Item(name, description, rarity, maximumRarity),
    healingAmount(std::max(0, healingAmount))
{
}

ItemType Potion::getItemType() const
{
    return ItemType::Potion;
}

void Potion::use(Player& player) const
{
    player.heal(healingAmount);
}

int Potion::getHealingAmount() const
{
    return healingAmount;
}