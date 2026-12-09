#include "player.h"
#include <utility>
#include <algorithm>
#include <cmath>

Player::Player(int maxHealth, qreal movementSpeed,
               const QPointF& position)
    : Character(maxHealth, movementSpeed, position)
{
}

void Player::move(const QPointF& direction, qreal deltaTime)
{
    moveInDirection(direction, deltaTime);
}

void Player::takeDamage(int amount)
{
    if (amount <= 0)
        return;

    int remainingDamage = amount;

    const Shield* equippedShield = equipment.getShield();

    if (equippedShield)
    {
        remainingDamage = std::max(
            0, remainingDamage - equippedShield->getBlockAmount());
    }

    const Armor* equippedArmor = equipment.getArmor();

    if (equippedArmor)
    {
        const qreal reduction =
            equippedArmor->getDamageReduction();

        remainingDamage = static_cast<int>(
            std::lround(remainingDamage * (1.0 - reduction)));
    }

    Character::takeDamage(remainingDamage);
}

bool Player::equipMainWeapon(std::size_t index)
{
    auto item = inventory.takeItem(index);
    if (!item) return false;

    if (equipment.equipMainWeapon(item)) return true;

    inventory.addItem(item);
    return false;
}

bool Player::equipArmor(std::size_t index)
{
    auto item = inventory.takeItem(index);
    if (!item) return false;

    if (equipment.equipArmor(item)) return true;

    inventory.addItem(item);
    return false;
}

bool Player::equipShield(std::size_t index)
{
    auto item = inventory.takeItem(index);
    if (!item) return false;

    if (equipment.equipShield(item)) return true;

    inventory.addItem(item);
    return false;
}

bool Player::equipSecondaryWeapon(std::size_t index)
{
    auto item = inventory.takeItem(index);
    if (!item) return false;

    if (equipment.equipSecondaryWeapon(item)) return true;

    inventory.addItem(item);
    return false;
}

Inventory& Player::getInventory()
{
    return inventory;
}

const Inventory& Player::getInventory() const
{
    return inventory;
}

Equipment& Player::getEquipment()
{
    return equipment;
}

const Equipment& Player::getEquipment() const
{
    return equipment;
}