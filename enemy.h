#ifndef ENEMY_H
#define ENEMY_H

#include "character.h"

class Player;

// Vereiste 8: 8. useful and correct abstract base class
// Enemy bevat gemeenschappelijke eigenschappen van alle vijanden.
// Door de abstracte functie moet iedere concrete vijand zijn eigen gedrag definiëren.

class Enemy : public Character
{
public:
    Enemy(int maxHealth, qreal movementSpeed, int damage,
          qreal detectionRange, qreal attackRange,
          qreal attackCooldown,
          const QPointF& position = QPointF());

    ~Enemy() override = default;

    // Vereiste 9: 9. useful and correct virtual function
    // Iedere vijand implementeert zijn eigen gedrag via deze functie.
    virtual void updateBehavior(const Player& player, qreal deltaTime) = 0;
    int getDamage() const;
    qreal getDetectionRange() const;
    qreal getAttackRange() const;
    qreal getAttackCooldown() const;

private:
    int damage;
    qreal detectionRange;
    qreal attackRange;
    qreal attackCooldown;
};

#endif // ENEMY_H