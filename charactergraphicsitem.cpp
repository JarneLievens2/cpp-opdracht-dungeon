#include "charactergraphicsitem.h"
#include "character.h"

#include <QPainter>
#include <QColor>

CharacterGraphicsItem::CharacterGraphicsItem(
    const Character* character,
    QGraphicsItem* parent)
    : QGraphicsObject(parent),
    character(character)
{
    syncFromCharacter();
}

QRectF CharacterGraphicsItem::boundingRect() const
{
    return QRectF(-12, -12, 24, 24);
}

void CharacterGraphicsItem::paint(
    QPainter* painter,
    const QStyleOptionGraphicsItem*,
    QWidget*)
{
    painter->setRenderHint(QPainter::Antialiasing, false);
    painter->setPen(Qt::NoPen);

    const QColor outline("#252333");
    const QColor hood("#614365");
    const QColor skin("#E8B98D");
    const QColor tunic("#286FA5");
    const QColor highlight("#56A6D3");
    const QColor shadow("#194568");
    const QColor gold("#E2B34F");
    const QColor boots("#59382E");

    // Hoofd en kap
    painter->fillRect(-7, -11, 14, 9, outline);
    painter->fillRect(-6, -10, 12, 7, hood);
    painter->fillRect(-5, -7, 10, 4, skin);
    painter->fillRect(-5, -10, 10, 2, outline);

    // Ogen
    painter->fillRect(-3, -6, 2, 2, outline);
    painter->fillRect(2, -6, 2, 2, outline);

    // Lichaam
    painter->fillRect(-8, -2, 16, 12, outline);
    painter->fillRect(-7, -1, 14, 10, shadow);
    painter->fillRect(-5, -1, 10, 8, tunic);
    painter->fillRect(-4, 0, 3, 5, highlight);

    // Armen
    painter->fillRect(-10, 0, 3, 6, outline);
    painter->fillRect(-9, 1, 2, 4, skin);

    painter->fillRect(7, 0, 3, 6, outline);
    painter->fillRect(8, 1, 2, 4, skin);

    // Riem
    painter->fillRect(-6, 5, 12, 2, gold);

    // Laarzen
    painter->fillRect(-7, 8, 6, 3, outline);
    painter->fillRect(-6, 8, 4, 2, boots);

    painter->fillRect(1, 8, 6, 3, outline);
    painter->fillRect(2, 8, 4, 2, boots);

    // Klein zwaard
    painter->fillRect(9, -6, 2, 7, outline);
    painter->fillRect(10, -5, 1, 5, QColor("#DDE8F0"));
    painter->fillRect(8, 0, 4, 2, gold);
}

void CharacterGraphicsItem::syncFromCharacter()
{
    if (character)
        setPos(character->getPosition());
}