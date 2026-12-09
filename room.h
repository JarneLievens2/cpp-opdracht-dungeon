#ifndef ROOM_H
#define ROOM_H

#include "enemy.h"

#include <vector>
#include <memory>
#include <cstddef>

class Player;

class Room
{
public:
    Room();
    ~Room();

    bool addEnemy(std::unique_ptr<Enemy> enemy);

    void updateEnemies(const Player& player, qreal deltaTime);

    bool isCleared() const;

    std::size_t getEnemyCount() const;

private:
    // Vereiste 6: 6. useful and correct object composition (explain why)
    // Room bezit de vijanden in deze kamer. Wanneer Room wordt vernietigd,
    // worden de bijbehorende vijandobjecten automatisch verwijderd.
    std::vector<std::unique_ptr<Enemy>> enemies;
};

#endif // ROOM_H