#include "player.h"

Player::Player(int maxHealth, qreal movementSpeed,
               const QPointF& position)
    : Character(maxHealth, movementSpeed, position)
{
}

void Player::move(const QPointF& direction, qreal deltaTime)
{
    moveInDirection(direction, deltaTime);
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