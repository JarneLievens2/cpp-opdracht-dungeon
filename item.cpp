#include "item.h"

Item::Item(const QString& name, const QString& description,
           Rarity rarity, Rarity maximumRarity)
    : name(name),
    description(description),
    rarity(rarity),
    maximumRarity(maximumRarity)
{
    if (static_cast<int>(maximumRarity) < static_cast<int>(rarity))
        this->maximumRarity = rarity;
}

const QString& Item::getName() const
{
    return name;
}

const QString& Item::getDescription() const
{
    return description;
}

Rarity Item::getRarity() const
{
    return rarity;
}

Rarity Item::getMaximumRarity() const
{
    return maximumRarity;
}

bool Item::canUpgrade() const
{
    return static_cast<int>(rarity) < static_cast<int>(maximumRarity);
}

bool Item::upgradeRarity()
{
    if (!canUpgrade())
        return false;

    rarity = static_cast<Rarity>(static_cast<int>(rarity) + 1);
    return true;
}