#ifndef EQUIPMENT_H
#define EQUIPMENT_H

#include "weapon.h"
#include "armor.h"
#include "shield.h"

#include <memory>

class Equipment
{
public:
    bool equipMainWeapon(std::unique_ptr<Item>& item);
    bool equipSecondaryWeapon(std::unique_ptr<Item>& item);
    bool equipArmor(std::unique_ptr<Item>& item);
    bool equipShield(std::unique_ptr<Item>& item);

    std::unique_ptr<Item> unequipMainWeapon();
    std::unique_ptr<Item> unequipSecondaryWeapon();
    std::unique_ptr<Item> unequipArmor();
    std::unique_ptr<Item> unequipShield();

    const Weapon* getMainWeapon() const;
    const Weapon* getSecondaryWeapon() const;
    const Armor* getArmor() const;
    const Shield* getShield() const;

private:
    std::unique_ptr<Weapon> mainWeapon;
    std::unique_ptr<Weapon> secondaryWeapon;
    std::unique_ptr<Armor> armor;
    std::unique_ptr<Shield> shield;
};

#endif // EQUIPMENT_H