#include "player.h"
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