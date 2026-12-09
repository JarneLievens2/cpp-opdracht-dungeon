#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "charactergraphicsitem.h"

#include <QGraphicsView>
#include <QVBoxLayout>
#include <QLayout>
#include <QTimer>
#include <QKeyEvent>
#include <QPainter>
#include <QColor>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow),
    player(100, 160.0),
    gameView(nullptr),
    playerGraphics(nullptr),
    movementTimer(new QTimer(this))
{
    ui->setupUi(this);

    QLayout *layout = ui->centralwidget->layout();
    if (!layout) {
        layout = new QVBoxLayout(ui->centralwidget);
    }
    layout->setContentsMargins(0, 0, 0, 0);
    gameView = new QGraphicsView(ui->centralwidget);
    layout->addWidget(gameView);

    scene.setSceneRect(-320, -240, 640, 480);
    scene.setBackgroundBrush(QColor(28, 30, 40));

    gameView->setScene(&scene);
    gameView->setRenderHint(QPainter::Antialiasing, false);
    gameView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    gameView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    gameView->setAlignment(Qt::AlignCenter);

    gameView->setFocusPolicy(Qt::NoFocus);
    gameView->viewport()->setFocusPolicy(Qt::NoFocus);
    ui->centralwidget->setFocusPolicy(Qt::NoFocus);

    playerGraphics = new CharacterGraphicsItem(&player);
    scene.addItem(playerGraphics);
    setFocusPolicy(Qt::StrongFocus);
    setFocus();

    connect(movementTimer, &QTimer::timeout,
            this, &MainWindow::updatePlayerMovement);

    movementClock.start();
    movementTimer->start(16);
}

MainWindow::~MainWindow()
{
    movementTimer->stop();
    delete ui;
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    const int key = event->key();

    if (key == Qt::Key_Z || key == Qt::Key_Q ||
        key == Qt::Key_S || key == Qt::Key_D) {
        if (!event->isAutoRepeat())
            pressedKeys.insert(key);

        event->accept();
        return;
    }

    QMainWindow::keyPressEvent(event);
}
void MainWindow::keyReleaseEvent(QKeyEvent *event)
{
    if (!event->isAutoRepeat())
        pressedKeys.remove(event->key());

    QMainWindow::keyReleaseEvent(event);
}

void MainWindow::updatePlayerMovement()
{
    const qreal deltaTime = std::min<qreal>(
        0.05, static_cast<qreal>(movementClock.restart()) / 1000.0
        );

    QPointF direction;

    if (pressedKeys.contains(Qt::Key_Z))
        direction.ry() -= 1;
    if (pressedKeys.contains(Qt::Key_S))
        direction.ry() += 1;
    if (pressedKeys.contains(Qt::Key_Q))
        direction.rx() -= 1;
    if (pressedKeys.contains(Qt::Key_D))
        direction.rx() += 1;

    player.move(direction, deltaTime);
    playerGraphics->syncFromCharacter();
}