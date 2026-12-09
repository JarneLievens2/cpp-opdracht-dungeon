#include "charger.h"
#include "player.h"
#include <cmath>

Charger::Charger(int maxHealth, qreal movementSpeed, int damage,
                 qreal detectionRange, qreal attackRange,
                 qreal attackCooldown, const QPointF& position)
    : Enemy(maxHealth, movementSpeed, damage,
            detectionRange, attackRange, attackCooldown, position)
{
}

void Charger::updateBehavior(const Player& player, qreal deltaTime)
{
    const QPointF direction = player.getPosition() - getPosition();
    const qreal distance = std::hypot(direction.x(), direction.y());

    if (distance > getDetectionRange() || distance <= getAttackRange())
        return;

    const qreal normalSpeed = getMovementSpeed();

    setMovementSpeed(normalSpeed * 2.5);
    moveInDirection(direction, deltaTime);
    setMovementSpeed(normalSpeed);
}