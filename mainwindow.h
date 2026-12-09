#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QElapsedTimer>
#include <QSet>
#include "player.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class CharacterGraphicsItem;
class QGraphicsView;
class QTimer;
class QKeyEvent;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private:
    Ui::MainWindow *ui;

    Player player;
    QGraphicsScene scene;

    QGraphicsView *gameView;
    CharacterGraphicsItem *playerGraphics;
    QTimer *movementTimer;

    QElapsedTimer movementClock;
    QSet<int> pressedKeys;

    void updatePlayerMovement();
};

#endif // MAINWINDOW_H