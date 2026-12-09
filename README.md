# Dungeon Rogue

## Over het project
Een 2D fantasy roguelike-game gemaakt in C++ met Qt.

## Doel van het project
- Dungeons verkennen met willekeurig gecombineerde kamers.
- Verschillende vijanden en eindbazen verslaan.
- Wapens, schilden, armor en andere voorwerpen verzamelen.
- Uitrusting verbeteren.
- Permanente checkpoints vrijspelen.
- Een veilige basis gebruiken om de uitrusting te beheren.

## UML-diagram

Dit klassendiagram toont de geplande architectuur van Dungeon Rogue. Het bevat de belangrijkste klassen, attributen, methodes en relaties tussen de verschillende onderdelen van de game.

```mermaid
classDiagram
direction TB

%% =========================
%% GAMEBEHEER
%% =========================

class Game {
    -currentState: GameState
    +startRun(startLevel: int) void
    +returnToBase() void
    +handlePlayerDeath() void
    +saveGame() void
    +loadGame() void
}

class GameState {
    <<enumeration>>
    MainMenu
    Base
    Dungeon
    GameOver
}

class Run {
    -startLevel: int
    -isActive: bool
    +start(level: int) void
    +completeLevel() void
    +advanceToNextLevel() void
    +returnToBase() void
    +endRun() void
}

class PlayerProgress {
    -highestUnlockedCheckpoint: int
    +unlockCheckpoint(level: int) void
    +getHighestUnlockedCheckpoint() int
    +saveProgress() void
    +loadProgress() void
}

%% =========================
%% PERSONAGES EN VIJANDEN
%% =========================

class Character {
    -health: int
    -maxHealth: int
    -movementSpeed: qreal
    -position: QPointF
    +takeDamage(amount: int) void
    +isAlive() bool
    +getHealth() int
    +getMaxHealth() int
    +getMovementSpeed() qreal
    +setMovementSpeed(speed: qreal) void
    +getPosition() QPointF
    +setPosition(position: QPointF) void
}

class Player {
    +move(direction: QPointF) void
    +aimAt(target: QPointF) void
    +attack() void
    +switchWeapon() void
    +takeDamage(amount: int) void
}

class Enemy {
    <<abstract>>
    -damage: int
    -detectionRange: qreal
    -attackRange: qreal
    -attackCooldown: qreal
    -dropChance: qreal
    +updateBehavior(player: Player) void*
    +attack(player: Player) void
}

class Chaser {
    +updateBehavior(player: Player) void
}

class Shooter {
    +updateBehavior(player: Player) void
}

class Charger {
    +updateBehavior(player: Player) void
}

class Boss {
    -isCheckpointBoss: bool
    +updateBehavior(player: Player) void
}

%% =========================
%% ITEMS EN UITRUSTING
%% =========================

class Item {
    <<abstract>>
    -name: QString
    -description: QString
    -rarity: Rarity
    -maximumRarity: Rarity
    +getItemType() ItemType*
}

class Weapon {
    -damage: int
    -attackSpeed: qreal
    -range: qreal
    +attack(owner: Character, direction: QPointF) void
}

class Armor {
    -damageReduction: qreal
    -bonusHearts: int
}

class Shield {
    -blockAmount: int
}

class Potion {
    -healingAmount: int
    +use(player: Player) void
}

class Rarity {
    <<enumeration>>
    Common
    Uncommon
    Rare
    Epic
    Legendary
    Mythic
}

class ItemType {
    <<enumeration>>
    Weapon
    Armor
    Shield
    Potion
}

class Inventory {
    -maxSlots: int
    -usedSlots: int
    +addItem(item: Item) bool
    +removeItem(item: Item) bool
    +hasFreeSlot() bool
}

class Equipment {
    +equipItem(item: Item) bool
    +unequipItem(type: ItemType) bool
    +switchWeapon() void
    +getBonusHearts() int
}

%% =========================
%% DUNGEON EN KAMERS
%% =========================

class Dungeon {
    -currentLevelNumber: int
    +generateLevel() void
    +advanceToNextLevel() void
    +getCurrentLevel() Level
}

class Level {
    -levelNumber: int
    +generateRooms() void
    +isCompleted() bool
    +getRooms() RoomList
}

class Room {
    -roomType: RoomType
    -cleared: bool
    +isCleared() bool
    +addEnemy(enemy: Enemy) void
    +addItem(item: Item) void
    +removeEnemy(enemy: Enemy) void
}

class RoomType {
    <<enumeration>>
    Start
    Normal
    Treasure
    Boss
    Secret
}

class RoomTemplate {
    -templateId: QString
    -roomType: RoomType
    -width: int
    -height: int
    +createRoom() Room
}

class RoomTemplateLibrary {
    +getRandomTemplate(type: RoomType) RoomTemplate
}

class Door {
    -direction: DoorDirection
    -isLocked: bool
    -purpose: DoorPurpose
    +unlock() void
    +lock() void
    +canPass() bool
    +use(game: Game) void
}

class DoorDirection {
    <<enumeration>>
    Up
    Down
    Left
    Right
}

class DoorPurpose {
    <<enumeration>>
    RoomConnection
    ReturnToBase
    NextLevel
}

class Obstacle {
    -position: QPointF
    -size: QSizeF
    -blocksMovement: bool
    +getPosition() QPointF
    +blocksMovement() bool
}

class Projectile {
    -damage: int
    -speed: qreal
    -position: QPointF
    -direction: QPointF
    -faction: Faction
    -active: bool
    +update(deltaTime: qreal) void
    +deactivate() void
    +isActive() bool
    +getDamage() int
}

class Faction {
    <<enumeration>>
    Player
    Enemy
}

%% =========================
%% BASE EN INTERACTIEVE STATIONS
%% =========================

class Base {
    +interactWithStation(station: BaseStation) void
}

class BaseStation {
    <<abstract>>
    +interact(game: Game) void*
}

class StorageStation {
    +interact(game: Game) void
}

class UpgradeStation {
    +interact(game: Game) void
    +combineTwoIdenticalItems(first: Item, second: Item) bool
}

class DungeonEntrance {
    +interact(game: Game) void
    +chooseStartLevel(level: int) bool
}

%% =========================
%% GRAFISCHE WEERGAVE - QT
%% =========================

class MainWindow {
}

class GameView {
}

class GameScene {
    -game: Game
    -currentRoom: Room
    +setCurrentRoom(room: Room) void
    +handleMovementInput() void
    +handleAimInput() void
    +renderCurrentLocation() void
}

class CharacterGraphicsItem {
    -character: Character
    +boundingRect() QRectF
    +shape() QPainterPath
    +paint() void
    +syncFromCharacter() void
}

class QMainWindow
class QGraphicsView
class QGraphicsScene
class QGraphicsObject

%% =========================
%% OVERERVING
%% =========================

Character <|-- Player
Character <|-- Enemy

Enemy <|-- Chaser
Enemy <|-- Shooter
Enemy <|-- Charger
Enemy <|-- Boss

Item <|-- Weapon
Item <|-- Armor
Item <|-- Shield
Item <|-- Potion

BaseStation <|-- StorageStation
BaseStation <|-- UpgradeStation
BaseStation <|-- DungeonEntrance

QMainWindow <|-- MainWindow
QGraphicsView <|-- GameView
QGraphicsScene <|-- GameScene
QGraphicsObject <|-- CharacterGraphicsItem

%% =========================
%% GAME EN RUN
%% =========================

Game "1" *-- "1" Base : bezit
Game "1" *-- "1" Player : beheert
Game "1" *-- "1" PlayerProgress : bewaart
Game "1" *-- "0..1" Run : actieve run

Run "0..*" --> "1" Player : gebruikt speler
Run "1" *-- "1" Dungeon : bezit

%% =========================
%% INVENTORY EN EQUIPMENT
%% =========================

Player "1" *-- "1" Inventory : tijdelijke inventory
Player "1" *-- "1" Equipment : uitrusting

PlayerProgress "1" *-- "1" Inventory : permanente opslag

Inventory "1" *-- "0..*" Item : bewaart items

Equipment "1" *-- "0..1" Weapon : hoofdwapen
Equipment "1" *-- "0..1" Weapon : secundair wapen
Equipment "1" *-- "0..1" Armor : armor
Equipment "1" *-- "0..1" Shield : schild

%% =========================
%% DUNGEON EN KAMERS
%% =========================

Dungeon "1" *-- "1" Level : actief level
Level "1" *-- "1..*" Room : bevat kamers

Level ..> RoomTemplateLibrary : gebruikt
RoomTemplateLibrary "1" *-- "1..*" RoomTemplate
RoomTemplate ..> Room : maakt kamer

Room "1" *-- "0..*" Enemy : bevat vijanden
Room "1" *-- "0..*" Item : gronditems
Room "1" *-- "0..4" Door : bevat deuren
Room "1" *-- "0..*" Obstacle : bevat obstakels
Room "1" *-- "0..*" Projectile : bevat projectielen

Door "0..*" --> "0..1" Room : bestemmingskamer
Door ..> Game : voert deuractie uit

Weapon ..> Projectile : maakt projectielen
Enemy ..> Projectile : vuurt projectielen af

%% =========================
%% BASE STATIONS
%% =========================

Base "1" *-- "1..*" BaseStation : bevat stations

StorageStation ..> PlayerProgress : beheert opslag
UpgradeStation ..> PlayerProgress : verbetert items
DungeonEntrance ..> Game : start een run
DungeonEntrance ..> PlayerProgress : controleert checkpoints

%% =========================
%% QT WEERGAVE
%% =========================

MainWindow "1" *-- "1" Game
MainWindow "1" *-- "1" GameScene
MainWindow "1" *-- "1" GameView

GameView --> GameScene : toont scene

GameScene --> Game : gebruikt spelgegevens
GameScene --> Room : toont kamer
GameScene --> Base : toont basis
GameScene --> Player : verwerkt spelerinvoer

GameScene "1" *-- "0..*" CharacterGraphicsItem : beheert graphics
CharacterGraphicsItem --> Character : visuele weergave
```

## Installatie en uitvoering
Wordt later aangevuld.
