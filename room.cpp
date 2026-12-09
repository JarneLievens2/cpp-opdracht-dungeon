#include "room.h"
#include "player.h"

#include <utility>

Room::Room() = default;

Room::~Room() = default;

bool Room::addEnemy(std::unique_ptr<Enemy> enemy)
{
    if (!enemy)
        return false;

    enemies.push_back(std::move(enemy));
    return true;
}

// Vereiste 5: 5. useful and correct polymorphism (explain why)
// Room beheert verschillende soorten vijanden via Enemy-pointers.
// Door updateBehavior() aan te roepen via de basisklasse,
// voert iedere vijand zijn eigen overschreven gedrag uit.
void Room::updateEnemies(const Player& player, qreal deltaTime)
{
    for (const auto& enemy : enemies)
    {
        if (enemy && enemy->isAlive())
        {
            enemy->updateBehavior(player, deltaTime);
        }
    }
}
bool Room::isCleared() const
{
    for (const auto& enemy : enemies)
    {
        if (enemy && enemy->isAlive())
            return false;
    }

    return true;
}

std::size_t Room::getEnemyCount() const
{
    return enemies.size();
}