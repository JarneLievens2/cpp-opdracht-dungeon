#ifndef SHIELD_H
#define SHIELD_H

#include "item.h"

class Shield : public Item
{
public:
    Shield(const QString& name, const QString& description,
           Rarity rarity, Rarity maximumRarity,
           int blockAmount);

    ItemType getItemType() const override;

    int getBlockAmount() const;

private:
    int blockAmount;
};

#endif // SHIELD_H