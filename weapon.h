#ifndef WEAPON_H
#define WEAPON_H

#include "item.h"

class Weapon : public Item
{
public:
    Weapon(const QString& name, const QString& description,
           Rarity rarity, Rarity maximumRarity,
           int damage, qreal attackSpeed, qreal range);

    ItemType getItemType() const override;

    int getDamage() const;
    qreal getAttackSpeed() const;
    qreal getRange() const;

private:
    int damage;
    qreal attackSpeed;
    qreal range;
};

#endif // WEAPON_H