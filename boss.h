#ifndef BOSS_H
#define BOSS_H

#include "enemy.h"

class Boss : public Enemy
{
public:
    Boss(int maxHealth, qreal movementSpeed, int damage,
         qreal detectionRange, qreal attackRange,
         qreal attackCooldown, bool isCheckpointBoss,
         const QPointF& position = QPointF());

    void updateBehavior(const Player& player, qreal deltaTime) override;

    bool isCheckpointBoss() const;

private:
    bool checkpointBoss;
};

#endif // BOSS_H