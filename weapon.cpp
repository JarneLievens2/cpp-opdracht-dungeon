#include "weapon.h"
#include <algorithm>

Weapon::Weapon(const QString& name, const QString& description,
               Rarity rarity, Rarity maximumRarity,
               int damage, qreal attackSpeed, qreal range)
    : Item(name, description, rarity, maximumRarity),
    damage(std::max(0, damage)),
    attackSpeed(std::max(qreal(0), attackSpeed)),
    range(std::max(qreal(0), range))
{
}

ItemType Weapon::getItemType() const
{
    return ItemType::Weapon;
}

int Weapon::getDamage() const
{
    return damage;
}

qreal Weapon::getAttackSpeed() const
{
    return attackSpeed;
}

qreal Weapon::getRange() const
{
    return range;
}