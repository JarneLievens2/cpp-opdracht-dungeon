#ifndef PLAYER_H
#define PLAYER_H

#include "character.h"
#include "inventory.h"
#include "equipment.h"
#include <cstddef>

#include <QPointF>

// Vereiste 4: 4. useful and correct inheritance (explain why)
// Player erft van Character en hergebruikt daardoor de algemene eigenschappen
// en functies voor gezondheid, beweging en positie. Player voegt daar
// eigen functionaliteit aan toe, zoals Inventory en Equipment.
class Player : public Character
{
public:
    Player(int maxHealth, qreal movementSpeed,
           const QPointF& position = QPointF());

    void move(const QPointF& direction, qreal deltaTime);

    void takeDamage(int amount) override;

    bool equipMainWeapon(std::size_t inventoryIndex);
    bool equipSecondaryWeapon(std::size_t inventoryIndex);
    bool equipArmor(std::size_t inventoryIndex);
    bool equipShield(std::size_t inventoryIndex);

    Inventory& getInventory();
    const Inventory& getInventory() const;

    Equipment& getEquipment();
    const Equipment& getEquipment() const;

private:
    // Vereiste 6: 6. useful and correct object composition (explain why)
    // Player bezit een eigen Inventory en Equipment. Deze objecten
    // worden samen met Player aangemaakt en vernietigd.

    Inventory inventory;
    Equipment equipment;
};

#endif // PLAYER_H