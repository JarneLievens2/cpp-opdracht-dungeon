#ifndef ARMOR_H
#define ARMOR_H

#include "item.h"

class Armor : public Item
{
public:
    Armor(const QString& name, const QString& description,
          Rarity rarity, Rarity maximumRarity,
          qreal damageReduction, int bonusHearts);

    ItemType getItemType() const override;

    qreal getDamageReduction() const;
    int getBonusHearts() const;

private:
    qreal damageReduction;
    int bonusHearts;
};

#endif // ARMOR_H