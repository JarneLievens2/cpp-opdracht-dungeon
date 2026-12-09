#include "character.h"
#include <algorithm>
#include <cmath>

void Character::moveInDirection(const QPointF& direction, qreal deltaTime)
{
    if (deltaTime <= 0)
        return;

    const qreal length = std::hypot(direction.x(), direction.y());

    if (length == 0)
        return;

    const QPointF normalizedDirection(
        direction.x() / length,
        direction.y() / length
        );

    position += normalizedDirection * movementSpeed * deltaTime;
}

Character::Character(int maxHealth, qreal movementSpeed,
                     const QPointF& position)
    : health(std::max(1, maxHealth)),
    maxHealth(std::max(1, maxHealth)),
    movementSpeed(std::max(qreal(0), movementSpeed)),
    position(position)
{
}

void Character::takeDamage(int amount)
{
    if (amount <= 0)
        return;

    health = std::max(0, health - amount);
}

void Character::heal(int amount)
{
    if (amount <= 0)
        return;

    const int missingHealth = maxHealth - health;

    if (amount >= missingHealth)
        health = maxHealth;
    else
        health += amount;
}

bool Character::isAlive() const
{
    return health > 0;
}

int Character::getHealth() const
{
    return health;
}

int Character::getMaxHealth() const
{
    return maxHealth;
}

qreal Character::getMovementSpeed() const
{
    return movementSpeed;
}

const QPointF& Character::getPosition() const
{
    return position;
}

void Character::setMovementSpeed(qreal speed)
{
    if (speed >= 0)
        movementSpeed = speed;
}

void Character::setPosition(const QPointF& position)
{
    this->position = position;
}