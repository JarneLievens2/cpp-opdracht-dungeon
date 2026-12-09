#include "chaser.h"
#include "player.h"
#include <cmath>

Chaser::Chaser(int maxHealth, qreal movementSpeed, int damage,
               qreal detectionRange, qreal attackRange,
               qreal attackCooldown, const QPointF& position)
    : Enemy(maxHealth, movementSpeed, damage,
            detectionRange, attackRange, attackCooldown, position)
{
}

void Chaser::updateBehavior(const Player& player, qreal deltaTime)
{
    const QPointF direction = player.getPosition() - getPosition();

    const qreal distance = std::hypot(direction.x(), direction.y());

    if (distance > getDetectionRange() || distance <= getAttackRange())
        return;

    moveInDirection(direction, deltaTime);
}