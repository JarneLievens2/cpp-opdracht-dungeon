#ifndef CHARGER_H
#define CHARGER_H

#include "enemy.h"

class Charger : public Enemy
{
public:
    Charger(int maxHealth, qreal movementSpeed, int damage,
            qreal detectionRange, qreal attackRange,
            qreal attackCooldown,
            const QPointF& position = QPointF());

    void updateBehavior(const Player& player, qreal deltaTime) override;
};

#endif // CHARGER_H