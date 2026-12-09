#ifndef POTION_H
#define POTION_H

#include "item.h"

class Player;

class Potion : public Item
{
public:
    Potion(const QString& name, const QString& description,
           Rarity rarity, Rarity maximumRarity,
           int healingAmount);

    ItemType getItemType() const override;

    void use(Player& player) const;

    int getHealingAmount() const;

private:
    int healingAmount;
};

#endif // POTION_H