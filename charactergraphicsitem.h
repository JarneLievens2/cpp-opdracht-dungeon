#ifndef CHARACTERGRAPHICSITEM_H
#define CHARACTERGRAPHICSITEM_H

#include <QGraphicsObject>

class Character;

class CharacterGraphicsItem : public QGraphicsObject
{
    Q_OBJECT

public:
    explicit CharacterGraphicsItem(
        const Character* character,
        QGraphicsItem* parent = nullptr
        );

    QRectF boundingRect() const override;

    void paint(QPainter* painter,
               const QStyleOptionGraphicsItem* option,
               QWidget* widget = nullptr) override;

    void syncFromCharacter();

private:
    const Character* character;
};

#endif // CHARACTERGRAPHICSITEM_H