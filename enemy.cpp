#include "enemy.h"
#include <algorithm>

Enemy::Enemy(int maxHealth, qreal movementSpeed, int damage,
             qreal detectionRange, qreal attackRange,
             qreal attackCooldown, const QPointF& position)
    : Character(maxHealth, movementSpeed, position),
    damage(std::max(0, damage)),
    detectionRange(std::max(qreal(0), detectionRange)),
    attackRange(std::max(qreal(0), attackRange)),
    attackCooldown(std::max(qreal(0), attackCooldown))
{
}

int Enemy::getDamage() const
{
    return damage;
}

qreal Enemy::getDetectionRange() const
{
    return detectionRange;
}

qreal Enemy::getAttackRange() const
{
    return attackRange;
}

qreal Enemy::getAttackCooldown() const
{
    return attackCooldown;
}