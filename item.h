#ifndef ITEM_H
#define ITEM_H

#include <QString>

enum class Rarity
{
    Common,
    Uncommon,
    Rare,
    Epic,
    Legendary,
    Mythic
};

enum class ItemType
{
    Weapon,
    Armor,
    Shield,
    Potion
};

// Vereiste 8: 8. useful and correct abstract base class
// Item bevat de gemeenschappelijke eigenschappen van alle voorwerpen.
// Concrete itemklassen moeten hun eigen type implementeren.

class Item
{
public:
    Item(const QString& name, const QString& description,
         Rarity rarity, Rarity maximumRarity);

    virtual ~Item() = default;

    virtual ItemType getItemType() const = 0;

    const QString& getName() const;
    const QString& getDescription() const;
    Rarity getRarity() const;
    Rarity getMaximumRarity() const;

    bool canUpgrade() const;
    bool upgradeRarity();

private:
    QString name;
    QString description;
    Rarity rarity;
    Rarity maximumRarity;
};

#endif // ITEM_H