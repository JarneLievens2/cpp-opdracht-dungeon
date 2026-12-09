#include "boss.h"
#include "player.h"

#include <cmath>

Boss::Boss(int maxHealth, qreal movementSpeed, int damage,
           qreal detectionRange, qreal attackRange,
           qreal attackCooldown, bool isCheckpointBoss,
           const QPointF& position)
    : Enemy(maxHealth, movementSpeed, damage,
            detectionRange, attackRange, attackCooldown, position),
    checkpointBoss(isCheckpointBoss)
{
}

bool Boss::isCheckpointBoss() const
{
    return checkpointBoss;
}

void Boss::updateBehavior(const Player& player, qreal deltaTime)
{
    const QPointF direction = player.getPosition() - getPosition();
    const qreal distance = std::hypot(direction.x(), direction.y());

    if (distance > getDetectionRange() || distance <= getAttackRange())
        return;

    const qreal normalSpeed = getMovementSpeed();

    const qreal speedMultiplier = checkpointBoss ? 1.75 : 1.25;

    setMovementSpeed(normalSpeed * speedMultiplier);
    moveInDirection(direction, deltaTime);
    setMovementSpeed(normalSpeed);
}