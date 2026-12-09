#ifndef CHARACTER_H
#define CHARACTER_H

#include <QPointF>

// Vereiste 2: 2. useful and correct abstraction (explain why)
// Character groepeert de gemeenschappelijke eigenschappen en functies
// van alle personages. Player en Enemy hoeven deze niet zelf te dupliceren.

// Vereiste 7: 7. useful and correct base class
// Character is de basisklasse waarvan Player en Enemy overerven.
// Hierdoor delen beide klassen dezelfde basisfunctionaliteit.

class Character
{
public:
    Character(int maxHealth, qreal movementSpeed,
              const QPointF& position = QPointF());

    virtual ~Character() = default;

    virtual void takeDamage(int amount);

    bool isAlive() const;

    void heal(int amount);

    int getHealth() const;
    int getMaxHealth() const;
    qreal getMovementSpeed() const;
    const QPointF& getPosition() const;

    void setMovementSpeed(qreal speed);
    void setPosition(const QPointF& position);

    // Vereiste 3: 3. useful and correct encapsulation (explain why)
    // De attributen zijn private zodat andere klassen ze niet rechtstreeks
    // kunnen aanpassen. Getters en setters zorgen voor gecontroleerde toegang.

protected:
    void moveInDirection(const QPointF& direction, qreal deltaTime);

private:
    int health;
    int maxHealth;
    qreal movementSpeed;
    QPointF position;
};

#endif // CHARACTER_H