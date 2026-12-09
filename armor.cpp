#include "armor.h"
#include <algorithm>

Armor::Armor(const QString& name, const QString& description,
             Rarity rarity, Rarity maximumRarity,
             qreal damageReduction, int bonusHearts)
    : Item(name, description, rarity, maximumRarity),
    damageReduction(std::max(qreal(0),
                             std::min(qreal(1), damageReduction))),
    bonusHearts(std::max(0, bonusHearts))
{
}

ItemType Armor::getItemType() const
{
    return ItemType::Armor;
}

qreal Armor::getDamageReduction() const
{
    return damageReduction;
}

int Armor::getBonusHearts() const
{
    return bonusHearts;
}