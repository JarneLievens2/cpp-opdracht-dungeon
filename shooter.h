#ifndef SHOOTER_H
#define SHOOTER_H

#include "enemy.h"

class Shooter : public Enemy
{
public:
    Shooter(int maxHealth, qreal movementSpeed, int damage,
            qreal detectionRange, qreal attackRange,
            qreal attackCooldown,
            const QPointF& position = QPointF());

    void updateBehavior(const Player& player, qreal deltaTime) override;
};

#endif // SHOOTER_H