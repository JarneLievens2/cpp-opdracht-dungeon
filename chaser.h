#ifndef CHASER_H
#define CHASER_H

#include "enemy.h"

class Chaser : public Enemy
{
public:
    Chaser(int maxHealth, qreal movementSpeed, int damage,
           qreal detectionRange, qreal attackRange,
           qreal attackCooldown,
           const QPointF& position = QPointF());

    void updateBehavior(const Player& player, qreal deltaTime) override;
};

#endif // CHASER_H