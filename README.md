# Dungeon Rogue

## Over het project
Een 2D fantasy roguelike-game gemaakt in C++ met Qt.

## Huidige stand
De huidige code bevat de basis voor personages, vijanden, items, inventory, equipment en kamers. Ook is er een eerste Qt-speelvenster met een zichtbare speler en ZQSD-beweging. De dungeon-generatie, Game/Run-beheer, basisstations, projectielen en uitgebreidere kamerweergave zijn nog gepland.

## Doel van het project
- Dungeons verkennen met willekeurig gecombineerde kamers.
- Verschillende vijanden en eindbazen verslaan.
- Wapens, schilden, armor en andere voorwerpen verzamelen.
- Uitrusting verbeteren.
- Permanente checkpoints vrijspelen.
- Een veilige basis gebruiken om de uitrusting te beheren.

## UML-diagram

Dit klassendiagram toont de volledige geplande architectuur van Dungeon Rogue. De bestaande C++-klassen zijn weergegeven met hun huidige attributen en methodes. Onderdelen die nog niet in de code zitten, zijn onderdeel van het ontwerp en worden later geïmplementeerd.

```mermaid
classDiagram
    direction TB

    %% =========================
    %% GAMEBEHEER
    %% =========================

    class Game {
        <<gepland>>
        -currentState: GameState
        +startRun(startLevel: int) void
        +returnToBase() void
        +handlePlayerDeath() void
        +saveGame() void
        +loadGame() void
    }

    class GameState {
        <<gepland>>
        <<enumeration>>
        MainMenu
        Base
        Dungeon
        GameOver
    }

    class Run {
        <<gepland>>
        -startLevel: int
        -isActive: bool
        +start(level: int) void
        +completeLevel() void
        +advanceToNextLevel() void
        +returnToBase() void
        +endRun() void
    }

    class PlayerProgress {
        <<gepland>>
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
        +Character(maxHealth: int, movementSpeed: qreal, position: QPointF)
        +~Character() 
        +takeDamage(amount: int) void
        +isAlive() bool
        +heal(amount: int) void
        +getHealth() int
        +getMaxHealth() int
        +getMovementSpeed() qreal
        +getPosition() const QPointF&
        +setMovementSpeed(speed: qreal) void
        +setPosition(position: QPointF) void
        #moveInDirection(direction: QPointF, deltaTime: qreal) void
    }

    class Player {
        +Player(maxHealth: int, movementSpeed: qreal, position: QPointF)
        +move(direction: QPointF, deltaTime: qreal) void
        +takeDamage(amount: int) void
        +equipMainWeapon(inventoryIndex: size_t) bool
        +equipSecondaryWeapon(inventoryIndex: size_t) bool
        +equipArmor(inventoryIndex: size_t) bool
        +equipShield(inventoryIndex: size_t) bool
        +getInventory() Inventory&
        +getInventory() const Inventory&
        +getEquipment() Equipment&
        +getEquipment() const Equipment&
        -inventory: Inventory
        -equipment: Equipment
    }

    class Enemy {
        <<abstract>>
        -damage: int
        -detectionRange: qreal
        -attackRange: qreal
        -attackCooldown: qreal
        +Enemy(maxHealth: int, movementSpeed: qreal, damage: int, detectionRange: qreal, attackRange: qreal, attackCooldown: qreal, position: QPointF)
        +~Enemy()
        +updateBehavior(player: const Player&, deltaTime: qreal) void
        +getDamage() int
        +getDetectionRange() qreal
        +getAttackRange() qreal
        +getAttackCooldown() qreal
    }

    class Chaser {
        +Chaser(maxHealth: int, movementSpeed: qreal, damage: int, detectionRange: qreal, attackRange: qreal, attackCooldown: qreal, position: QPointF)
        +updateBehavior(player: const Player&, deltaTime: qreal) void
    }

    class Shooter {
        +Shooter(maxHealth: int, movementSpeed: qreal, damage: int, detectionRange: qreal, attackRange: qreal, attackCooldown: qreal, position: QPointF)
        +updateBehavior(player: const Player&, deltaTime: qreal) void
    }

    class Charger {
        +Charger(maxHealth: int, movementSpeed: qreal, damage: int, detectionRange: qreal, attackRange: qreal, attackCooldown: qreal, position: QPointF)
        +updateBehavior(player: const Player&, deltaTime: qreal) void
    }

    class Boss {
        -checkpointBoss: bool
        +Boss(maxHealth: int, movementSpeed: qreal, damage: int, detectionRange: qreal, attackRange: qreal, attackCooldown: qreal, isCheckpointBoss: bool, position: QPointF)
        +updateBehavior(player: const Player&, deltaTime: qreal) void
        +isCheckpointBoss() bool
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
        +Item(name: QString, description: QString, rarity: Rarity, maximumRarity: Rarity)
        +~Item()
        +getItemType() ItemType
        +getName() QString
        +getDescription() QString
        +getRarity() Rarity
        +getMaximumRarity() Rarity
        +canUpgrade() bool
        +upgradeRarity() bool
    }

    class Weapon {
        -damage: int
        -attackSpeed: qreal
        -range: qreal
        +Weapon(name: QString, description: QString, rarity: Rarity, maximumRarity: Rarity, damage: int, attackSpeed: qreal, range: qreal)
        +getItemType() ItemType
        +getDamage() int
        +getAttackSpeed() qreal
        +getRange() qreal
    }

    class Armor {
        -damageReduction: qreal
        -bonusHearts: int
        +Armor(name: QString, description: QString, rarity: Rarity, maximumRarity: Rarity, damageReduction: qreal, bonusHearts: int)
        +getItemType() ItemType
        +getDamageReduction() qreal
        +getBonusHearts() int
    }

    class Shield {
        -blockAmount: int
        +Shield(name: QString, description: QString, rarity: Rarity, maximumRarity: Rarity, blockAmount: int)
        +getItemType() ItemType
        +getBlockAmount() int
    }

    class Potion {
        -healingAmount: int
        +Potion(name: QString, description: QString, rarity: Rarity, maximumRarity: Rarity, healingAmount: int)
        +getItemType() ItemType
        +use(player: Player&) void
        +getHealingAmount() int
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
        -items: vector~unique_ptr~Item~~
        -maxSlots: size_t
        +Inventory(maxSlots: size_t = 20)
        +addItem(item: unique_ptr~Item~&) bool
        +takeItem(index: size_t) unique_ptr~Item~
        +getItem(index: size_t) Item*
        +getItem(index: size_t) const Item*
        +hasFreeSlot() bool
        +getItemCount() size_t
        +getMaxSlots() size_t
    }

    class Equipment {
        -mainWeapon: unique_ptr~Weapon~
        -secondaryWeapon: unique_ptr~Weapon~
        -armor: unique_ptr~Armor~
        -shield: unique_ptr~Shield~
        +equipMainWeapon(item: unique_ptr~Item~&) bool
        +equipSecondaryWeapon(item: unique_ptr~Item~&) bool
        +equipArmor(item: unique_ptr~Item~&) bool
        +equipShield(item: unique_ptr~Item~&) bool
        +unequipMainWeapon() unique_ptr~Item~
        +unequipSecondaryWeapon() unique_ptr~Item~
        +unequipArmor() unique_ptr~Item~
        +unequipShield() unique_ptr~Item~
        +getMainWeapon() const Weapon*
        +getSecondaryWeapon() const Weapon*
        +getArmor() const Armor*
        +getShield() const Shield*
    }

    %% =========================
    %% DUNGEON EN KAMERS
    %% =========================

    class Dungeon {
        <<gepland>>
        -currentLevelNumber: int
        +generateLevel() void
        +advanceToNextLevel() void
        +getCurrentLevel() Level
    }

    class Level {
        <<gepland>>
        -levelNumber: int
        +generateRooms() void
        +isCompleted() bool
        +getRooms() RoomList
    }

    class Room {
        -enemies: vector~unique_ptr~Enemy~~
        +Room()
        +~Room()
        +addEnemy(enemy: unique_ptr~Enemy~) bool
        +updateEnemies(player: const Player&, deltaTime: qreal) void
        +isCleared() bool
        +getEnemyCount() size_t
    }

    class RoomType {
        <<gepland>>
        <<enumeration>>
        Start
        Normal
        Treasure
        Boss
        Secret
    }

    class RoomTemplate {
        <<gepland>>
        -templateId: QString
        -roomType: RoomType
        -width: int
        -height: int
        +createRoom() Room
    }

    class RoomTemplateLibrary {
        <<gepland>>
        +getRandomTemplate(type: RoomType) RoomTemplate
    }

    class Door {
        <<gepland>>
        -direction: DoorDirection
        -isLocked: bool
        -purpose: DoorPurpose
        +unlock() void
        +lock() void
        +canPass() bool
        +use(game: Game) void
    }

    class DoorDirection {
        <<gepland>>
        <<enumeration>>
        Up
        Down
        Left
        Right
    }

    class DoorPurpose {
        <<gepland>>
        <<enumeration>>
        RoomConnection
        ReturnToBase
        NextLevel
    }

    class Obstacle {
        <<gepland>>
        -position: QPointF
        -size: QSizeF
        -blocksMovement: bool
        +getPosition() const QPointF&
        +blocksMovement() bool
    }

    class Projectile {
        <<gepland>>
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
        <<gepland>>
        <<enumeration>>
        Player
        Enemy
    }

    %% =========================
    %% BASE EN INTERACTIEVE STATIONS
    %% =========================

    class Base {
        <<gepland>>
        +interactWithStation(station: BaseStation) void
    }

    class BaseStation {
        <<gepland>>
        <<abstract>>
        +interact(game: Game) void
    }

    class StorageStation {
        <<gepland>>
        +interact(game: Game) void
    }

    class UpgradeStation {
        <<gepland>>
        +interact(game: Game) void
        +combineTwoIdenticalItems(first: Item, second: Item) bool
    }

    class DungeonEntrance {
        <<gepland>>
        +interact(game: Game) void
        +chooseStartLevel(level: int) bool
    }

    %% =========================
    %% GRAFISCHE WEERGAVE - QT
    %% =========================

    class MainWindow {
        -ui: Ui::MainWindow*
        -player: Player
        -scene: QGraphicsScene
        -gameView: QGraphicsView*
        -playerGraphics: CharacterGraphicsItem*
        -movementTimer: QTimer*
        -movementClock: QElapsedTimer
        -pressedKeys: QSet<int>
        +MainWindow(parent: QWidget*)
        +keyPressEvent(event: QKeyEvent*) void
        +keyReleaseEvent(event: QKeyEvent*) void
        -updatePlayerMovement() void
    }

    class GameView {
        <<gepland>>
    }

    class GameScene {
        <<gepland>>
        -game: Game*
        -currentRoom: Room*
        +setCurrentRoom(room: Room*) void
        +handleMovementInput() void
        +handleAimInput() void
        +renderCurrentLocation() void
    }

    class CharacterGraphicsItem {
        -character: const Character*
        +CharacterGraphicsItem(character: const Character*, parent: QGraphicsItem*)
        +boundingRect() QRectF
        +paint(painter: QPainter*, option: QStyleOptionGraphicsItem*, widget: QWidget*) void
        +syncFromCharacter() void
    }

    class QMainWindow
    class QGraphicsView
    class QGraphicsScene
    class QGraphicsObject
    class QTimer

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
    Room "1" *-- "0..*" Item : gronditems (gepland)
    Room "1" *-- "0..4" Door : bevat deuren (gepland)
    Room "1" *-- "0..*" Obstacle : bevat obstakels (gepland)
    Room "1" *-- "0..*" Projectile : bevat projectielen (gepland)
    Door "0..*" --> "0..1" Room : bestemmingskamer
    Door ..> Game : voert deuractie uit
    Weapon ..> Projectile : gebruikt projectielen (gepland)
    Enemy ..> Projectile : vuurt projectielen af (gepland)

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

    MainWindow "1" *-- "1" Player : bezit speler
    MainWindow "1" *-- "1" QGraphicsScene : bezit scene
    MainWindow "1" *-- "1" QGraphicsView : toont scene
    MainWindow "1" *-- "1" QTimer : bewegingstimer
    QGraphicsView --> QGraphicsScene : toont scene
    QGraphicsScene "1" *-- "1" CharacterGraphicsItem : beheert graphics
    MainWindow --> CharacterGraphicsItem : synchroniseert positie
    CharacterGraphicsItem --> Character : toont (niet-eigenaarschap)

    %% Toekomstige koppelingen wanneer GameScene en GameView worden gebouwd
    MainWindow ..> Game : toekomstige koppeling (gepland)
    GameView --> GameScene : toont scene (gepland)
    GameScene --> Game : gebruikt spelgegevens (gepland)
    GameScene --> Room : toont kamer (gepland)
    GameScene --> Base : toont basis (gepland)
    GameScene --> Player : verwerkt spelerinvoer (gepland)
    GameScene ..> CharacterGraphicsItem : beheert graphics (gepland)
```

### Toelichting bij het diagram
- `Character` is de basisklasse voor `Player` en `Enemy`.
- `Enemy` en `Item` zijn abstracte basisklassen. Hun concrete subklassen implementeren hun eigen virtuele functies.
- `Player` bezit zijn tijdelijke `Inventory` en `Equipment`.
- `Inventory`, `Equipment` en `Room` beheren hun objecten met `std::unique_ptr`. Het eigenaarschap wordt daardoor duidelijk toegewezen.
- De `Run` gebruikt de bestaande `Player`, maar bezit die niet. De speler blijft dus bestaan wanneer een run eindigt.
- `CharacterGraphicsItem` houdt een niet-eigenaarschap pointer naar een `Character` en bezit het karakterobject niet. De `GameScene` beheert de grafische items.
- Onderdelen met het label **gepland** behoren tot het volledige ontwerp, maar zijn nog niet in de huidige code geïmplementeerd.

## Installatie en uitvoering
Wordt later aangevuld.
