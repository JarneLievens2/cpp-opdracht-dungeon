#include "equipment.h"

#include <utility>

bool Equipment::equipMainWeapon(std::unique_ptr<Item>& item)
{
    if (!item || mainWeapon)
        return false;

    Weapon* weapon = dynamic_cast<Weapon*>(item.get());

    if (!weapon)
        return false;

    item.release();
    mainWeapon.reset(weapon);
    return true;
}

bool Equipment::equipSecondaryWeapon(std::unique_ptr<Item>& item)
{
    if (!item || secondaryWeapon)
        return false;

    Weapon* weapon = dynamic_cast<Weapon*>(item.get());

    if (!weapon)
        return false;

    item.release();
    secondaryWeapon.reset(weapon);
    return true;
}

bool Equipment::equipArmor(std::unique_ptr<Item>& item)
{
    if (!item || armor)
        return false;

    Armor* armorItem = dynamic_cast<Armor*>(item.get());

    if (!armorItem)
        return false;

    item.release();
    armor.reset(armorItem);
    return true;
}

bool Equipment::equipShield(std::unique_ptr<Item>& item)
{
    if (!item || shield)
        return false;

    Shield* shieldItem = dynamic_cast<Shield*>(item.get());

    if (!shieldItem)
        return false;

    item.release();
    shield.reset(shieldItem);
    return true;
}

std::unique_ptr<Item> Equipment::unequipMainWeapon()
{
    return std::move(mainWeapon);
}

std::unique_ptr<Item> Equipment::unequipSecondaryWeapon()
{
    return std::move(secondaryWeapon);
}

std::unique_ptr<Item> Equipment::unequipArmor()
{
    return std::move(armor);
}

std::unique_ptr<Item> Equipment::unequipShield()
{
    return std::move(shield);
}

const Weapon* Equipment::getMainWeapon() const
{
    return mainWeapon.get();
}

const Weapon* Equipment::getSecondaryWeapon() const
{
    return secondaryWeapon.get();
}

const Armor* Equipment::getArmor() const
{
    return armor.get();
}

const Shield* Equipment::getShield() const
{
    return shield.get();
}