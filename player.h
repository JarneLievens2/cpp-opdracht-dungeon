#ifndef PLAYER_H
#define PLAYER_H

#include "character.h"
#include <QPointF>

// Vereiste 4: 4. useful and correct inheritance (explain why)
// Player erft van Character en hergebruikt daardoor de gemeenschappelijke
// eigenschappen en functies. Zo vermijden we dubbele code.

class Player : public Character
{
public:
    Player(int maxHealth, qreal movementSpeed,
           const QPointF& position = QPointF());

    void move(const QPointF& direction, qreal deltaTime);
};

#endif // PLAYER_H