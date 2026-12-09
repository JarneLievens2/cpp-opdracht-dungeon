#include "shooter.h"
#include "player.h"

#include <cmath>

Shooter::Shooter(int maxHealth, qreal movementSpeed, int damage,
                 qreal detectionRange, qreal attackRange,
                 qreal attackCooldown, const QPointF& position)
    : Enemy(maxHealth, movementSpeed, damage,
            detectionRange, attackRange, attackCooldown, position)
{
}

void Shooter::updateBehavior(const Player& player, qreal deltaTime)
{
    const QPointF direction = getPosition() - player.getPosition();

    const qreal distance = std::hypot(direction.x(), direction.y());

    if (distance > getDetectionRange() || distance >= getAttackRange())
        return;

    moveInDirection(direction, deltaTime);
}