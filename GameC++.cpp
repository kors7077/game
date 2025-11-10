#include <raylib.h>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <cmath>
#include <map>

struct Player {
    Vector2 position;
    Vector2 size;
    float speed;
    float baseSpeed;
    int health;
    int maxHealth;
    int score;
    int zombiesKilled;
    bool isInvincible;
    float invincibleTimer;
    Color color;
    int coins;
    float nitroBoost;
    float nitroTimer;
    bool hasShield;
    float shieldTimer;
    int damage;
    int baseDamage;
    bool hasWeapon;
    int weaponLevel;
    bool hasArmor;
    int armorLevel;

    // Новые улучшения
    bool hasSaw;
    float sawTimer;
    bool hasNPC;
    int npcDamage;
    float npcAttackTimer;
    bool hasRocket;
    int rocketCount;
    float rocketTimer;

    // Система стрельбы
    float shootCooldown;
    float shootTimer;
    float bulletSpeed;

    // Базовое оружие (доступно с начала игры)
    bool hasBasicWeapon;
    float basicWeaponCooldown;
    float basicWeaponTimer;
    int basicWeaponDamage;
    int ammo;
    float reloadTimer;

    // Система скорости за убийства
    float speedBoost;
    int comboCount;
    float comboResetTimer;

    // Садистские фишки
    float slowDownTimer;
    bool isSlowed;
    std::string currentSticker;
    float stickerTimer;
    int stickersUsed;

    // НОВОЕ: Прогресс гонки
    float raceProgress;
    bool finished;
    int finishPosition;
};

struct Zombie {
    Vector2 position;
    Vector2 size;
    float speed;
    float baseSpeed;
    bool active;
    Color color;
    bool isBoss;
    int health;
    int maxHealth;
    int coinValue;
    int damage;
    float attackCooldown;
    bool hasCoin;
    int playerIndex;

    // Упрощенная траектория движения
    float pathTimer;
    float pathDuration;
    Vector2 startPosition;
    Vector2 endPosition;
    Vector2 velocity;

    // Анимация
    float animationTimer;
    int frame;
    float bobOffset;
    float bobSpeed;
};

struct PowerUp {
    Vector2 position;
    Vector2 size;
    int type;
    bool active;
    float spawnTime;
    float rotation;
    float bobOffset;
    float glowTimer;
};

struct Particle {
    Vector2 position;
    Vector2 velocity;
    float life;
    float maxLife;
    Color color;
    float size;
    float rotation;
    Color endColor;
};

struct Upgrade {
    std::string name;
    std::string description;
    int cost;
    int level;
    int maxLevel;
    float effectValue;
    bool purchased;
};

struct Coin {
    Vector2 position;
    Vector2 size;
    bool active;
    float spawnTime;
    int value;
    float rotation;
    float bobOffset;
    float glowTimer;
};

struct Bullet {
    Vector2 position;
    Vector2 velocity;
    bool active;
    int damage;
    Color color;
    float lifetime;
    float rotation;
    float trailTimer;
    int playerIndex;
};

class Game {
private:
    const int screenWidth = 1800;
    const int screenHeight = 1000;
    const int roadWidth = 600;

    std::vector<Player> players;
    std::vector<Zombie> zombies;
    std::vector<PowerUp> powerUps;
    std::vector<Particle> particles;
    std::vector<Upgrade> upgrades;
    std::vector<Coin> coins;
    std::vector<Bullet> bullets;

    // Улучшенные шрифты
    Font mainFont;
    Font titleFont;
    Font boldFont;
    Font smallFont;
    Font fancyFont;

    Texture2D player1Texture;
    Texture2D player2Texture;

    float zombieSpawnTimer = 0;
    float powerUpSpawnTimer = 0;
    float gameTimer = 0;
    float roadLineOffset = 0;
    const float roadSpeed = 5.0f;

    // Улучшенные цвета
    Color roadColor = { 50, 50, 60, 255 };
    Color roadLineColor = { 220, 220, 120, 255 };
    Color grassColor = { 30, 140, 50, 255 };
    Color skyColor = { 120, 180, 255, 255 };
    Color sunsetColor1 = { 255, 150, 50, 255 };
    Color sunsetColor2 = { 200, 80, 150, 255 };

    enum GameState { MENU, PLAYING, PAUSED, FINISHED, GAME_OVER };
    GameState gameState = MENU;
    GameState previousState = MENU;

    // НОВОЕ: Параметры гонки
    float raceDistance = 5000.0f; // Общая дистанция гонки
    float finishLineY = -5000.0f; // Y-координата финишной линии
    bool raceStarted = false;
    float raceTimer = 0.0f;
    int playersFinished = 0;

    // Система волн зомби (упрощена для гонки)
    int currentWave = 1;
    float waveTimer = 0;
    const float waveDuration = 30.0f;
    int zombiesInCurrentWave = 0;
    int zombiesKilledInWave = 0;

    // Магнит для монет
    float magnetRadius = 0.0f;
    const float baseMagnetRadius = 80.0f;

    // Текстуры (заглушки)
    Texture2D playerTexture;
    Texture2D zombieTexture;
    Texture2D coinTexture;
    Texture2D weaponTexture;
    Texture2D armorTexture;
    Texture2D backgroundTexture;

    // Анимации
    float globalAnimationTimer = 0.0f;
    float backgroundTimer = 0.0f;

    // Стикеры-издевательства
    std::vector<std::string> stickers = {
        "ТАМ ЗАРПЛАТА?",
        "ОБОГНАЛ, И ЧТО?",
        "НОВЫЙ РЕКОРД МЕДЛИННОСТИ?",
        "ЗОМБИ ТЕБЯ ЖАЛЕЮТ",
        "ПЕНСИОНЕРСКИЕ ПРАВА?",
        "ПРОСНИСЬ И ИДИ!",
        "ЭТО ТВОЙ МАКСИМУМ?",
        "МОЖЕТ СДАШЬСЯ?",
        "ТАКСИ ВЫЗВАТЬ?",
        "ГЛАЗА ПРОТРИ!"
    };

private:
    // Функция для расчета расстояния
    float CalculateDistance(Vector2 a, Vector2 b) {
        float dx = b.x - a.x;
        float dy = b.y - a.y;
        return sqrtf(dx * dx + dy * dy);
    }

    // Функция для нормализации вектора
    Vector2 NormalizeVector(Vector2 v) {
        float length = sqrtf(v.x * v.x + v.y * v.y);
        if (length > 0) {
            return { v.x / length, v.y / length };
        }
        return { 0, 0 };
    }

    void DrawRectangleGradientV(int posX, int posY, int width, int height, Color color1, Color color2) {
        int segments = height;
        for (int i = 0; i < segments; i++) {
            float t = (float)i / (float)segments;
            Color color = {
                (unsigned char)(color1.r + (color2.r - color1.r) * t),
                (unsigned char)(color1.g + (color2.g - color1.g) * t),
                (unsigned char)(color1.b + (color2.b - color1.b) * t),
                (unsigned char)(color1.a + (color2.a - color1.a) * t)
            };
            DrawRectangle(posX, posY + (i * height / segments), width, height / segments, color);
        }
    }

    void DrawRectangleGradientH(int posX, int posY, int width, int height, Color color1, Color color2) {
        int segments = width;
        for (int i = 0; i < segments; i++) {
            float t = (float)i / (float)segments;
            Color color = {
                (unsigned char)(color1.r + (color2.r - color1.r) * t),
                (unsigned char)(color1.g + (color2.g - color1.g) * t),
                (unsigned char)(color1.b + (color2.b - color1.b) * t),
                (unsigned char)(color1.a + (color2.a - color1.a) * t)
            };
            DrawRectangle(posX + (i * width / segments), posY, width / segments, height, color);
        }
    }

    // Функция для линейной интерполяции
    float Lerp(float a, float b, float t) {
        return a + t * (b - a);
    }

    Color LerpColor(Color a, Color b, float t) {
        return {
            (unsigned char)(a.r + (b.r - a.r) * t),
            (unsigned char)(a.g + (b.g - a.g) * t),
            (unsigned char)(a.b + (b.b - a.b) * t),
            (unsigned char)(a.a + (b.a - a.a) * t)
        };
    }

    // Функция для плавного движения
    Vector2 SmoothStep(Vector2 current, Vector2 target, float smoothness) {
        return {
            Lerp(current.x, target.x, smoothness),
            Lerp(current.y, target.y, smoothness)
        };
    }

    void DrawRoundedRectangleGradient(Vector2 position, Vector2 size, float roundness, int segments, Color color1, Color color2) {
        Rectangle rect = { position.x, position.y, size.x, size.y };
        DrawRectangleGradientV(rect.x, rect.y, rect.width, rect.height, color1, color2);
        DrawRectangleRoundedLines(rect, roundness, segments, 3, Fade(WHITE, 0.3f));
    }

public:
    Game() {
        InitWindow(screenWidth, screenHeight, "Zombie Road RACE - DUEL MODE");
        SetTargetFPS(60);

        // ЗАГРУЗКА ВАШЕГО JPG ФАЙЛА КАК ФОНА
        backgroundTexture = LoadTexture("background.png");

        // Если фон не загрузился, создаем простой фон
        if (backgroundTexture.id == 0) {
            Image bgImage = GenImageColor(screenWidth, screenHeight, BLUE);
            backgroundTexture = LoadTextureFromImage(bgImage);
            UnloadImage(bgImage);
        }
        Image image = LoadImage("player1.png");
        ImageCrop(&image, { 880,340,170,425 });
        player1Texture = LoadTextureFromImage(image);
        image = LoadImage("player2.png");
        ImageCrop(&image, { 880,340,170,425 });
        player2Texture = LoadTextureFromImage(image);
        UnloadImage(image);
        // Если текстуры не загрузились, создаем заглушки
        if (player1Texture.id == 0) {
            Image img = GenImageColor(60, 100, RED);
            player1Texture = LoadTextureFromImage(img);
            UnloadImage(img);
        }
        if (player2Texture.id == 0) {
            Image img = GenImageColor(60, 100, BLUE);
            player2Texture = LoadTextureFromImage(img);
            UnloadImage(img);
        }
        // ================================


        // Загрузка улучшенных шрифтов
        titleFont = LoadFontEx("resources/fonts/alagard.ttf", 96, 0, 0);
        if (titleFont.texture.id == 0) {
            titleFont = GetFontDefault();
        }

        mainFont = LoadFontEx("resources/fonts/alagard.ttf", 36, 0, 0);
        if (mainFont.texture.id == 0) {
            mainFont = GetFontDefault();
        }

        smallFont = LoadFontEx("resources/fonts/alagard.ttf", 24, 0, 0);
        if (smallFont.texture.id == 0) {
            smallFont = GetFontDefault();
        }

        boldFont = LoadFontEx("resources/fonts/alagard.ttf", 42, 0, 0);
        if (boldFont.texture.id == 0) {
            boldFont = mainFont;
        }

        fancyFont = LoadFontEx("resources/fonts/alagard.ttf", 48, 0, 0);
        if (fancyFont.texture.id == 0) {
            fancyFont = boldFont;
        }

        // Создаем простые текстуры
        playerTexture = GenTextureColor(60, 100, RED);
        zombieTexture = GenTextureColor(40, 60, GREEN);
        coinTexture = GenTextureColor(20, 20, GOLD);
        weaponTexture = GenTextureColor(30, 15, ORANGE);
        armorTexture = GenTextureColor(25, 25, BLUE);

        InitializePlayers();
        InitializeUpgrades();
        std::srand(std::time(0));

        // Инициализация таймеров волн
        waveTimer = waveDuration;
        zombiesInCurrentWave = 50;
    }

    ~Game() {
        UnloadTexture(backgroundTexture);
        UnloadTexture(playerTexture);
        UnloadTexture(zombieTexture);
        UnloadTexture(coinTexture);
        UnloadTexture(weaponTexture);
        UnloadTexture(armorTexture);

        UnloadTexture(player1Texture);
        UnloadTexture(player2Texture);

        if (mainFont.texture.id != 0 && mainFont.texture.id != GetFontDefault().texture.id) {
            UnloadFont(mainFont);
        }
        if (titleFont.texture.id != 0 && titleFont.texture.id != GetFontDefault().texture.id) {
            UnloadFont(titleFont);
        }
        if (smallFont.texture.id != 0 && smallFont.texture.id != GetFontDefault().texture.id) {
            UnloadFont(smallFont);
        }
        if (boldFont.texture.id != 0 && boldFont.texture.id != GetFontDefault().texture.id) {
            UnloadFont(boldFont);
        }
        if (fancyFont.texture.id != 0 && fancyFont.texture.id != GetFontDefault().texture.id) {
            UnloadFont(fancyFont);
        }
        CloseWindow();
    }

    void Run() {
        while (!WindowShouldClose()) {
            Update();
        }
    }

private:
    Texture2D GenTextureColor(int width, int height, Color color) {
        Image image = GenImageColor(width, height, color);
        Texture2D texture = LoadTextureFromImage(image);
        UnloadImage(image);
        return texture;
    }

    // Инициализация двух игроков
    void InitializePlayers() {
        players.clear();

        // Игрок 1 (Красный)
        Player player1;
        InitializePlayer(player1, 0);
        player1.position = { static_cast<float>(screenWidth) - 10.0f, static_cast<float>(screenHeight) - 150.0f };
        player1.color = { 220, 60, 60, 255 };
        players.push_back(player1);

        // Игрок 2 (Синий) - оставляем как было
        Player player2;
        InitializePlayer(player2, 1);
        player2.position = { static_cast<float>(screenWidth) * 3.0f / 4.0f - 30.0f, static_cast<float>(screenHeight) - 150.0f };
        player2.color = { 60, 120, 220, 255 };
        players.push_back(player2);
    }

    void InitializePlayer(Player& player, int playerIndex) {
        player.position = { static_cast<float>(screenWidth) / 2.6f - 30.0f, static_cast<float>(screenHeight) - 150.0f };
        player.size = { 60.0f, 100.0f };

        // ИЗМЕНЕНИЕ: Устанавливаем минимальную базовую скорость
        player.baseSpeed = 1.0f; // Минимальная скорость вместо 6.5f
        player.speed = player.baseSpeed;

        player.health = 100;
        player.maxHealth = 100;
        player.score = 0;
        player.zombiesKilled = 0;
        player.isInvincible = false;
        player.invincibleTimer = 0.f;
        player.color = { 220, 60, 60, 255 };
        player.coins = 50;
        player.nitroBoost = 0.0f;
        player.nitroTimer = 0.0f;
        player.hasShield = false;
        player.shieldTimer = 0.0f;
        player.damage = 30;
        player.baseDamage = 30;
        player.hasWeapon = true;
        player.weaponLevel = 1;
        player.hasArmor = false;
        player.armorLevel = 0;

        // Новые улучшения
        player.hasSaw = false;
        player.sawTimer = 0.0f;
        player.hasNPC = false;
        player.npcDamage = 25;
        player.npcAttackTimer = 0.0f;
        player.hasRocket = false;
        player.rocketCount = 0;
        player.rocketTimer = 0.0f;

        // Система стрельбы
        player.shootCooldown = 0.3f;
        player.shootTimer = 0.0f;
        player.bulletSpeed = 12.0f;

        // Базовое оружие (доступно с начала игры)
        player.hasBasicWeapon = true;
        player.basicWeaponCooldown = 0.7f; // Уменьшил кулдаун для быстрой стрельбы
        player.basicWeaponTimer = 0.0f;
        player.basicWeaponDamage = 15;
        player.ammo = 10; // Увеличил количество патронов
        player.reloadTimer = 0.0f;

        // ИЗМЕНЕНИЕ: Начинаем с 0 бонуса скорости
        player.speedBoost = 0.0f;
        player.comboCount = 0;
        player.comboResetTimer = 0.0f;

        // Садистские фишки
        player.slowDownTimer = 0.0f;
        player.isSlowed = false;
        player.currentSticker = "";
        player.stickerTimer = 0.0f;
        player.stickersUsed = 0;

        // НОВОЕ: Параметры гонки
        player.raceProgress = 0.0f;
        player.finished = false;
        player.finishPosition = 0;
    }

    void InitializeUpgrades() {
        upgrades = {
            {"Engine", "Increase maximum speed", 50, 0, 5, 1.0f, false},
            {"Armor", "Reduce damage taken", 75, 0, 5, 0.2f, false},
            {"Repair Kit", "Increase maximum health", 60, 0, 5, 40.0f, false},
            {"Nitro Boost", "Temporary speed bursts", 90, 0, 3, 4.0f, false},
            {"Magnet", "Attract coins from distance", 40, 0, 3, 50.0f, false},
            {"Weapon", "Increase attack damage", 80, 0, 5, 20.0f, false},
            {"Shield", "Temporary damage protection", 100, 0, 2, 10.0f, false},
            {"Saw Blade", "Instantly kill nearby zombies", 120, 0, 2, 15.0f, false},
            {"NPC Gunner", "Passenger that shoots zombies", 150, 0, 3, 25.0f, false},
            {"Rocket Launcher", "Powerful area damage", 200, 0, 2, 75.0f, false}
        };
    }

    void ApplyUpgrades() {
        for (auto& player : players) {
            // Speed boost
            player.baseSpeed = 2.0f + (upgrades[0].level * upgrades[0].effectValue); // ИЗМЕНЕНИЕ: Начинаем с 2.0f
            player.speed = player.baseSpeed + player.speedBoost;

            // Health upgrade
            player.maxHealth = 100 + (upgrades[2].level * upgrades[2].effectValue);

            // Damage upgrade
            player.damage = player.baseDamage + (upgrades[5].level * upgrades[5].effectValue);
            player.basicWeaponDamage = 15 + (upgrades[5].level * 5);

            // Magnet upgrade
            magnetRadius = baseMagnetRadius + (upgrades[4].level * upgrades[4].effectValue);

            // NPC damage upgrade
            player.npcDamage = 25 + (upgrades[8].level * 15);

            // Улучшение скорости стрельбы
            player.shootCooldown = 0.3f - (upgrades[5].level * 0.03f);
            player.basicWeaponCooldown = 0.2f - (upgrades[5].level * 0.02f);
            if (player.shootCooldown < 0.1f) player.shootCooldown = 0.1f;
            if (player.basicWeaponCooldown < 0.1f) player.basicWeaponCooldown = 0.1f;

            // Улучшение скорости пуль
            player.bulletSpeed = 12.0f + (upgrades[5].level * 1.5f);
        }
    }

    void StartNewWave() {
        currentWave++;
        zombiesInCurrentWave = 40 + currentWave * 5;
        zombiesKilledInWave = 0;
        waveTimer = waveDuration;

        // Добавляем бонусы за новую волну
        for (auto& player : players) {
            player.coins += currentWave * 5;
            player.score += currentWave * 150;
        }

        // Спавним power-up за новую волну
        SpawnPowerUp();
    }

    void CreateZombiePath(Zombie& zombie, int playerIndex) {
        float roadLeft, roadRight;

        // Разные пути для разных игроков
        if (playerIndex == 0) {
            // Красный игрок - левая полоса
            roadLeft = (static_cast<float>(screenWidth) - static_cast<float>(roadWidth)) / 2.0f + 100.0f;
            roadRight = roadLeft + static_cast<float>(roadWidth) / 2.0f - 20.0f;
        }
        else {
            // Синий игрок - правая полоса  
            roadLeft = (static_cast<float>(screenWidth) - static_cast<float>(roadWidth)) / 4.0f * 3.0f;
            roadRight = roadLeft + static_cast<float>(roadWidth) / 2.0f - 20.0f;
        }

        // Случайная стартовая позиция вверху экрана
        zombie.startPosition = {
            roadLeft + static_cast<float>(std::rand() % static_cast<int>(roadRight - roadLeft - zombie.size.x)),
            -zombie.size.y - static_cast<float>(std::rand() % 50)
        };

        // Конечная позиция - случайная точка внизу экрана
        zombie.endPosition = {
            roadLeft + static_cast<float>(std::rand() % static_cast<int>(roadRight - roadLeft - zombie.size.x)),
            static_cast<float>(screenHeight) + zombie.size.y
        };

        // Длительность пути
        zombie.pathDuration = 8.0f + static_cast<float>(std::rand() % 5);
        zombie.pathTimer = 0.0f;

        // Начальная позиция
        zombie.position = zombie.startPosition;

        // Анимация покачивания
        zombie.bobOffset = static_cast<float>(std::rand() % 100) / 100.0f * 3.14159f * 2.0f;
        zombie.bobSpeed = 2.0f + static_cast<float>(std::rand() % 100) / 100.0f;
    }

    void SpawnZombie() {
        if (zombiesInCurrentWave <= 0) return;

        Zombie zombie;
        zombie.size = { 40.0f, 60.0f };

        // Упрощенные настройки для гонки
        zombie.baseSpeed = (0.8f + (std::rand() % 3) * 0.2f) * 0.5f;
        zombie.speed = zombie.baseSpeed;
        zombie.active = true;
        zombie.health = 20;
        zombie.maxHealth = 20;
        zombie.damage = 5;
        zombie.attackCooldown = 0.0f;
        zombie.hasCoin = (std::rand() % 100) < 40;
        zombie.velocity = { 0, 0 };

        // Случайный игрок для зомби
        zombie.playerIndex = std::rand() % players.size();

        // Упрощенная траектория движения
        zombie.animationTimer = 0.0f;
        zombie.frame = 0;

        // Цвет в зависимости от здоровья
        float healthRatio = static_cast<float>(zombie.health) / static_cast<float>(zombie.maxHealth);
        zombie.color = {
            static_cast<unsigned char>(120 + (135 * (1 - healthRatio))),
            static_cast<unsigned char>(180 * healthRatio),
            static_cast<unsigned char>(80 * healthRatio),
            255
        };

        zombie.isBoss = false;
        zombie.coinValue = 5;

        // Создаем путь для зомби
        CreateZombiePath(zombie, zombie.playerIndex);

        zombies.push_back(zombie);
        zombiesInCurrentWave--;
    }

    void SpawnPowerUp() {
        PowerUp powerUp;
        powerUp.size = { 40.0f, 40.0f };

        // Балансировка вероятностей появления power-up'ов
        int powerUpType = std::rand() % 100;
        if (powerUpType < 20) powerUp.type = 2; // Монеты (20%)
        else if (powerUpType < 35) powerUp.type = 0; // Здоровье (15%)
        else if (powerUpType < 50) powerUp.type = 1; // Нитро (15%)
        else if (powerUpType < 60) powerUp.type = 3; // Щит (10%)
        else if (powerUpType < 75) powerUp.type = 5; // Оружие (15%)
        else if (powerUpType < 85) powerUp.type = 6; // Броня (10%)
        else if (powerUpType < 90) powerUp.type = 7; // Пила (5%)
        else if (powerUpType < 95) powerUp.type = 8; // NPC (5%)
        else powerUp.type = 9; // Ракетница (5%)

        powerUp.active = true;
        powerUp.spawnTime = static_cast<float>(GetTime());
        powerUp.rotation = 0.0f;
        powerUp.bobOffset = static_cast<float>(std::rand() % 100) / 100.0f * 3.14159f * 2.0f;
        powerUp.glowTimer = 0.0f;

        float roadLeft = (static_cast<float>(screenWidth) - static_cast<float>(roadWidth)) / 2.0f;
        powerUp.position = {
            roadLeft + static_cast<float>(std::rand() % static_cast<int>(static_cast<float>(roadWidth) - powerUp.size.x)),
            static_cast<float>(std::rand() % (screenHeight - 300)) + 100.0f
        };

        powerUps.push_back(powerUp);
    }

    void SpawnCoin(Vector2 position, int value = 1) {
        Coin coin;
        coin.position = position;
        coin.size = { 25.0f, 25.0f };
        coin.active = true;
        coin.spawnTime = static_cast<float>(GetTime());
        coin.value = value;
        coin.rotation = 0.0f;
        coin.bobOffset = static_cast<float>(std::rand() % 100) / 100.0f * 3.14159f * 2.0f;
        coin.glowTimer = 0.0f;
        coins.push_back(coin);
    }

    void SpawnBullet(Vector2 position, Vector2 velocity, int damage, Color color, int playerIndex) {
        Bullet bullet;
        bullet.position = position;
        bullet.velocity = velocity;
        bullet.active = true;
        bullet.damage = damage;
        bullet.color = color;
        bullet.lifetime = 3.0f;
        bullet.rotation = atan2f(velocity.y, velocity.x);
        bullet.trailTimer = 0.0f;
        bullet.playerIndex = playerIndex;
        bullets.push_back(bullet);
    }

    void AddParticles(Vector2 position, Color color, int count, bool isExplosion = false) {
        for (int i = 0; i < count; i++) {
            Particle p;
            p.position = position;

            if (isExplosion) {
                p.velocity = {
                    static_cast<float>(std::rand() % 300 - 150) / 10.0f,
                    static_cast<float>(std::rand() % 300 - 150) / 10.0f
                };
                p.life = 1.5f;
                p.maxLife = 1.5f;
                p.size = static_cast<float>(std::rand() % 12 + 4);
                p.endColor = Fade(color, 0.0f);
            }
            else {
                p.velocity = {
                    static_cast<float>(std::rand() % 100 - 50) / 8.0f,
                    static_cast<float>(std::rand() % 100 - 50) / 8.0f
                };
                p.life = static_cast<float>(std::rand() % 70 + 30) / 100.0f;
                p.maxLife = p.life;
                p.size = static_cast<float>(std::rand() % 6 + 2);
                p.endColor = Fade(color, 0.0f);
            }

            p.color = color;
            p.rotation = static_cast<float>(std::rand() % 360) * 3.14159f / 180.0f;
            particles.push_back(p);
        }
    }

    // Активация стикера-издевательства
    void ActivateSticker(Player& player, int targetPlayerIndex) {
        if (player.stickerTimer <= 0) {
            player.currentSticker = stickers[std::rand() % stickers.size()];
            player.stickerTimer = 3.0f;
            player.stickersUsed++;

            // Эффект для стикера
            AddParticles(players[targetPlayerIndex].position, PURPLE, 15);
        }
    }

    // Замедление соперника
    void SlowDownOpponent(Player& attacker, int targetPlayerIndex) {
        if (std::rand() % 100 < 10) { // 10% шанс
            players[targetPlayerIndex].isSlowed = true;
            players[targetPlayerIndex].slowDownTimer = 3.0f;
            players[targetPlayerIndex].speed *= 0.7f; // Замедление на 30%

            // Эффект замедления
            AddParticles(players[targetPlayerIndex].position, BLUE, 20);

            // Активируем стикер
            ActivateSticker(attacker, targetPlayerIndex);
        }
    }

    void UpdateParticles() {
        for (auto it = particles.begin(); it != particles.end();) {
            it->position.x += it->velocity.x;
            it->position.y += it->velocity.y;
            it->velocity.y += 0.08f;
            it->life -= 0.016f;
            it->rotation += 0.1f;

            if (it->life <= 0) {
                it = particles.erase(it);
            }
            else {
                ++it;
            }
        }
    }

    bool CheckZombieCollision(Vector2 testPosition, Vector2 size, int playerIndex) {
        Rectangle testRect = { testPosition.x, testPosition.y, size.x, size.y };

        for (auto& zombie : zombies) {
            if (!zombie.active || zombie.playerIndex != playerIndex) continue;

            Rectangle zombieRect = { zombie.position.x, zombie.position.y, zombie.size.x, zombie.size.y };
            if (CheckCollisionRecs(testRect, zombieRect)) {
                return true;
            }
        }
        return false;
    }

    void CheckCollisions() {
        // Проверяем столкновения для каждого игрока
        for (int i = 0; i < players.size(); i++) {
            auto& player = players[i];
            Rectangle playerRect = { player.position.x, player.position.y, player.size.x, player.size.y };

            // Столкновения с зомби
            for (auto& zombie : zombies) {
                if (!zombie.active || zombie.playerIndex != i) continue;

                Rectangle zombieRect = { zombie.position.x, zombie.position.y, zombie.size.x, zombie.size.y };

                if (CheckCollisionRecs(playerRect, zombieRect)) {
                    if (player.hasShield) {
                        // Щит поглощает урон и отталкивает зомби
                        AddParticles(player.position, SKYBLUE, 12);
                        zombie.health -= player.damage * 2;

                        if (zombie.health <= 0) {
                            zombie.active = false;
                            player.zombiesKilled++;
                            zombiesKilledInWave++;
                            player.score += zombie.isBoss ? 750 : 150;

                            // ИЗМЕНЕНИЕ: Увеличение скорости за убийство на 0.1
                            player.speedBoost += 0.1f;
                            player.speed = player.baseSpeed + player.speedBoost;

                            // Комбо система
                            player.comboCount++;
                            player.comboResetTimer = 2.0f;

                            // Проверка комбо
                            CheckCombo(player);

                            if (zombie.hasCoin) {
                                SpawnCoin(zombie.position, zombie.coinValue * 2);
                            }
                            AddParticles(zombie.position, zombie.color, 20, true);
                        }
                        else {
                            // Отталкивание зомби при щите
                            Vector2 direction = {
                                zombie.position.x - player.position.x,
                                zombie.position.y - player.position.y
                            };
                            direction = NormalizeVector(direction);
                            zombie.position.x += direction.x * 25.0f;
                            zombie.position.y += direction.y * 25.0f;
                        }
                    }
                    else if (!player.isInvincible) {
                        // Получение урона с учетом брони
                        float damageReduction = 1.0f - (upgrades[1].level * upgrades[1].effectValue);
                        int actualDamage = static_cast<int>(zombie.damage * damageReduction);
                        player.health -= actualDamage;

                        // ИЗМЕНЕНИЕ: Уменьшение скорости при столкновении на 0.2
                        player.speedBoost = std::max(0.0f, player.speedBoost - 0.2f);
                        player.speed = player.baseSpeed + player.speedBoost;

                        player.isInvincible = true;
                        player.invincibleTimer = 1.2f;

                        AddParticles(player.position, RED, 20, true);

                        // Отталкивание игрока
                        Vector2 direction = {
                            player.position.x - zombie.position.x,
                            player.position.y - zombie.position.y
                        };
                        float length = CalculateDistance({ 0,0 }, direction);
                        if (length > 0) {
                            direction.x /= length;
                            direction.y /= length;
                            player.position.x += direction.x * 25.0f;
                            player.position.y += direction.y * 25.0f;
                        }
                    }
                }
            }

            // Сбор power-up'ов
            for (auto& powerUp : powerUps) {
                if (!powerUp.active) continue;

                Rectangle powerUpRect = { powerUp.position.x, powerUp.position.y, powerUp.size.x, powerUp.size.y };

                if (CheckCollisionRecs(playerRect, powerUpRect)) {
                    ApplyPowerUp(powerUp.type, i);
                    AddParticles(powerUp.position, YELLOW, 15, true);
                    powerUp.active = false;
                }
            }

            // Сбор монет
            for (auto& coin : coins) {
                if (!coin.active) continue;

                Rectangle coinRect = { coin.position.x, coin.position.y, coin.size.x, coin.size.y };

                // Притягивание монет магнитом
                if (magnetRadius > 0) {
                    Vector2 coinCenter = { coin.position.x + coin.size.x / 2.0f, coin.position.y + coin.size.y / 2.0f };
                    Vector2 playerCenter = { player.position.x + player.size.x / 2.0f, player.position.y + player.size.y / 2.0f };
                    float distance = CalculateDistance(coinCenter, playerCenter);

                    if (distance < magnetRadius) {
                        Vector2 direction = {
                            playerCenter.x - coinCenter.x,
                            playerCenter.y - coinCenter.y
                        };
                        float dirLength = CalculateDistance({ 0,0 }, direction);
                        if (dirLength > 0) {
                            direction.x /= dirLength;
                            direction.y /= dirLength;
                            float attractionSpeed = 15.0f * (1.0f - distance / magnetRadius);
                            coin.position.x += direction.x * attractionSpeed;
                            coin.position.y += direction.y * attractionSpeed;
                        }
                    }
                }

                if (CheckCollisionRecs(playerRect, coinRect)) {
                    player.coins += coin.value;
                    player.score += coin.value * 15;
                    AddParticles(coin.position, GOLD, 10);
                    coin.active = false;
                }
            }

            // НОВОЕ: Проверка пересечения финишной линии
            if (!player.finished && player.position.y <= finishLineY) {
                player.finished = true;
                playersFinished++;
                player.finishPosition = playersFinished;
                player.score += (4 - player.finishPosition) * 500; // Бонус за позицию

                if (playersFinished == players.size()) {
                    gameState = FINISHED;
                }
            }
        }

        // Столкновения пуль с зомби
        for (auto& bullet : bullets) {
            if (!bullet.active) continue;

            Rectangle bulletRect = { bullet.position.x, bullet.position.y, 12.0f, 6.0f };

            for (auto& zombie : zombies) {
                if (!zombie.active) continue;

                Rectangle zombieRect = { zombie.position.x, zombie.position.y, zombie.size.x, zombie.size.y };

                if (CheckCollisionRecs(bulletRect, zombieRect)) {
                    zombie.health -= bullet.damage;
                    bullet.active = false;
                    AddParticles(bullet.position, bullet.color, 8);

                    if (zombie.health <= 0) {
                        zombie.active = false;

                        // Присваиваем убийство игроку, который выстрелил
                        if (bullet.playerIndex < players.size()) {
                            auto& killer = players[bullet.playerIndex];
                            killer.zombiesKilled++;
                            zombiesKilledInWave++;
                            killer.score += zombie.isBoss ? 750 : 150;

                            // ИЗМЕНЕНИЕ: Увеличение скорости за убийство на 0.1
                            killer.speedBoost += 0.1f;
                            killer.speed = killer.baseSpeed + killer.speedBoost;

                            // Комбо система
                            killer.comboCount++;
                            killer.comboResetTimer = 2.0f;

                            // Проверка комбо
                            CheckCombo(killer);

                            // Шанс замедлить соперника
                            int opponentIndex = (bullet.playerIndex + 1) % players.size();
                            SlowDownOpponent(killer, opponentIndex);
                        }

                        if (zombie.hasCoin) {
                            SpawnCoin(zombie.position, zombie.coinValue);
                        }
                        AddParticles(zombie.position, zombie.color, 18, true);
                    }
                    break;
                }
            }
        }

        // Границы дороги для каждого игрока
        for (int i = 0; i < players.size(); i++) {
            auto& player = players[i];
            float roadLeft, roadRight;

            if (i == 0) {
                roadLeft = (static_cast<float>(screenWidth) - static_cast<float>(roadWidth)) / 2.f + 100.0f;  // Сдвигаем левую границу вправо
                roadRight = roadLeft + static_cast<float>(roadWidth) / 2.0f + 100.0f;  // И правую тоже
            }
            else {
                roadLeft = (static_cast<float>(screenWidth) - static_cast<float>(roadWidth)) / 4.0f * 3.0f;
                roadRight = roadLeft + static_cast<float>(roadWidth) / 2.0f;
            }

            if (player.position.x < roadLeft) {
                player.position.x = roadLeft;
                AddParticles(player.position, GRAY, 8);
            }
            if (player.position.x + player.size.x > roadRight) {
                player.position.x = roadRight - player.size.x;
                AddParticles(player.position, GRAY, 8);
            }

            if (player.position.y < 50.0f) {
                player.position.y = 50.0f;
            }
        }
    }

    // Проверка комбо
    void CheckCombo(Player& player) {
        if (player.comboCount >= 3) {
            // Комбо x3: +1 патрон
            player.ammo++;
            AddParticles(player.position, ORANGE, 10);
        }
        if (player.comboCount >= 5) {
            // Комбо x5: временное ускорение
            player.speedBoost += 2.0f;
            player.speed = player.baseSpeed + player.speedBoost;
            AddParticles(player.position, YELLOW, 15);
        }
        if (player.comboCount >= 10) {
            // Комбо x10: активация ярости (авто-стрельба на 5 сек)
            player.basicWeaponCooldown *= 0.3f;
            AddParticles(player.position, RED, 20, true);
        }
    }

    Color GetPowerUpColor(int type) {
        switch (type) {
        case 0: return RED;
        case 1: return ORANGE;
        case 2: return GOLD;
        case 3: return BLUE;
        case 5: return ORANGE;
        case 6: return SKYBLUE;
        case 7: return ORANGE;
        case 8: return BLUE;
        case 9: return RED;
        default: return WHITE;
        }
    }

    void ApplyPowerUp(int type, int playerIndex) {
        auto& player = players[playerIndex];
        switch (type) {
        case 0: // Health
            player.health += 50;
            if (player.health > player.maxHealth) player.health = player.maxHealth;
            AddParticles(player.position, RED, 15);
            break;

        case 1: // Nitro
            player.nitroBoost = 3.0f + (upgrades[3].level * upgrades[3].effectValue);
            player.nitroTimer = 6.0f;
            AddParticles(player.position, ORANGE, 12);
            break;

        case 2: // Coins
            player.coins += 25;
            player.score += 200;
            AddParticles(player.position, GOLD, 20);
            break;

        case 3: // Shield
            player.hasShield = true;
            player.shieldTimer = 10.0f + (upgrades[6].level * upgrades[6].effectValue);
            AddParticles(player.position, BLUE, 15);
            break;

        case 5: // Weapon
            player.hasWeapon = true;
            player.weaponLevel++;
            player.damage = player.baseDamage + (player.weaponLevel * 25);
            AddParticles(player.position, ORANGE, 12);
            break;

        case 6: // Armor
            player.hasArmor = true;
            player.armorLevel++;
            AddParticles(player.position, SKYBLUE, 10);
            break;

        case 7: // Saw Blade
            player.hasSaw = true;
            player.sawTimer = 12.0f;
            AddParticles(player.position, ORANGE, 20);
            break;

        case 8: // NPC Gunner
            player.hasNPC = true;
            AddParticles(player.position, BLUE, 15);
            break;

        case 9: // Rocket Launcher
            player.hasRocket = true;
            player.rocketCount += 5;
            AddParticles(player.position, RED, 18);
            break;
        }
    }

    // Стрельба базовым оружием (только прямо вперед)
    void ShootBasicWeapon(int playerIndex) {
        auto& player = players[playerIndex];
        if (!player.hasBasicWeapon || player.basicWeaponTimer > 0 || player.ammo <= 0) return;

        Vector2 bulletPos = {
            player.position.x + player.size.x / 2.0f - 6.0f,
            player.position.y - 10.0f
        };

        // Стреляем прямо вперед с увеличенной скоростью
        SpawnBullet(bulletPos, { 0.0f, -15.0f }, player.basicWeaponDamage, YELLOW, playerIndex);

        // Используем патрон и устанавливаем кулдаун
        player.ammo--;
        player.basicWeaponTimer = player.basicWeaponCooldown;

        // Эффект выстрела
        AddParticles(bulletPos, YELLOW, 8);
    }

    void UpdateZombies(float deltaTime) {
        for (auto& zombie : zombies) {
            if (!zombie.active) continue;

            // Обновляем анимацию
            zombie.animationTimer += deltaTime;
            if (zombie.animationTimer >= 0.2f) {
                zombie.frame = (zombie.frame + 1) % 4;
                zombie.animationTimer = 0.0f;
            }

            // Движение по заранее заданному пути
            zombie.pathTimer += deltaTime;
            float t = zombie.pathTimer / zombie.pathDuration;

            if (t <= 1.0f) {
                // Линейная интерполяция между начальной и конечной позицией
                zombie.position.x = Lerp(zombie.startPosition.x, zombie.endPosition.x, t);
                zombie.position.y = Lerp(zombie.startPosition.y, zombie.endPosition.y, t);

                // Добавляем покачивание
                zombie.bobOffset += zombie.bobSpeed * deltaTime;
                zombie.position.x += sinf(zombie.bobOffset) * 2.0f;
            }
            else {
                // Зомби достиг конца пути - деактивируем
                zombie.active = false;
            }

            // Коолдаун атаки
            if (zombie.attackCooldown > 0) {
                zombie.attackCooldown -= deltaTime;
            }

            // Деспаун за пределами экрана
            if (zombie.position.y > static_cast<float>(screenHeight) + 200.0f ||
                zombie.position.x < -200.0f ||
                zombie.position.x > static_cast<float>(screenWidth) + 200.0f) {
                zombie.active = false;
            }
        }
    }

    void UpdateGame() {
        if (gameState != PLAYING) return;

        float deltaTime = GetFrameTime();
        gameTimer += deltaTime;
        globalAnimationTimer += deltaTime;
        backgroundTimer += deltaTime;

        // Движение дороги
        roadLineOffset += roadSpeed;
        if (roadLineOffset >= 80.0f) roadLineOffset = 0.0f;

        // Обновление каждого игрока
        for (int i = 0; i < players.size(); i++) {
            auto& player = players[i];

            // ОБНОВЛЕНИЕ ТАЙМЕРА СТРЕЛЬБЫ - ВАЖНОЕ ИСПРАВЛЕНИЕ
            if (player.basicWeaponTimer > 0) {
                player.basicWeaponTimer -= deltaTime;
            }

            // Перезарядка оружия когда кончились патроны
            if (player.ammo <= 0) {
                player.reloadTimer -= deltaTime;
                if (player.reloadTimer <= 0) {
                    player.ammo = 30; // Перезаряжаем 30 патронов
                    player.reloadTimer = 2.0f; // СБРОС таймера перезарядки
                }
            }

            if (player.finished) continue;

            // Управление машиной с физикой
            float maneuverability = 1.0f + (upgrades[0].level * 0.5f);
            float currentSpeed = player.speed;

            if (player.nitroTimer > 0) {
                currentSpeed += player.nitroBoost;
                player.nitroTimer -= deltaTime;
                if (player.nitroTimer <= 0) {
                    player.nitroBoost = 0.0f;
                }
            }

            // ИЗМЕНЕНИЕ: Добавляем движение вперед/назад для обоих игроков
            if (i == 0) {
                // Игрок 1: WASD + W/S для движения вперед/назад
                if (IsKeyDown(KEY_D)) {
                    player.position.x += currentSpeed * maneuverability;
                }
                if (IsKeyDown(KEY_A)) {
                    player.position.x -= currentSpeed * maneuverability;
                }
                // Движение вперед/назад
                if (IsKeyDown(KEY_W)) {
                    player.position.y -= currentSpeed * maneuverability;
                }
                if (IsKeyDown(KEY_S)) {
                    player.position.y += currentSpeed * maneuverability;
                }

                // Стрельба: Пробел - ИСПРАВЛЕННАЯ ПРОВЕРКА
                if (IsKeyDown(KEY_SPACE) && player.basicWeaponTimer <= 0 && player.ammo > 0) {
                    ShootBasicWeapon(i);
                }
            }
            else {
                // Игрок 2: Стрелки + Вверх/Вниз для движения вперед/назад
                if (IsKeyDown(KEY_RIGHT)) {
                    player.position.x += currentSpeed * maneuverability;
                }
                if (IsKeyDown(KEY_LEFT)) {
                    player.position.x -= currentSpeed * maneuverability;
                }
                // Движение вперед/назад
                if (IsKeyDown(KEY_UP)) {
                    player.position.y -= currentSpeed * maneuverability;
                }
                if (IsKeyDown(KEY_DOWN)) {
                    player.position.y += currentSpeed * maneuverability;
                }

                // Стрельба: Правая кнопка Ctrl - ИСПРАВЛЕННАЯ ПРОВЕРКА
                if (IsKeyDown(KEY_RIGHT_CONTROL) && player.basicWeaponTimer <= 0 && player.ammo > 0) {
                    ShootBasicWeapon(i);
                }
            }

            // НОВОЕ: Обновление прогресса гонки
            player.raceProgress = (finishLineY - player.position.y) / (finishLineY - (static_cast<float>(screenHeight) - 150.0f));
            player.raceProgress = std::max(0.0f, std::min(1.0f, player.raceProgress));

            // Невидимость после получения урона
            if (player.isInvincible) {
                player.invincibleTimer -= deltaTime;
                if (player.invincibleTimer <= 0) {
                    player.isInvincible = false;
                }
            }

            // Щит
            if (player.hasShield) {
                player.shieldTimer -= deltaTime;
                if (player.shieldTimer <= 0) {
                    player.hasShield = false;
                    AddParticles(player.position, BLUE, 10);
                }
            }

            // Пила
            if (player.hasSaw) {
                player.sawTimer -= deltaTime;

                // Убиваем зомби рядом с игроком
                float sawRadius = 130.0f;
                for (auto& zombie : zombies) {
                    if (!zombie.active || zombie.playerIndex != i) continue;

                    Vector2 zombieCenter = { zombie.position.x + zombie.size.x / 2.0f, zombie.position.y + zombie.size.y / 2.0f };
                    Vector2 playerCenter = { player.position.x + player.size.x / 2.0f, player.position.y + player.size.y / 2.0f };
                    float distance = CalculateDistance(zombieCenter, playerCenter);

                    if (distance < sawRadius) {
                        zombie.health = 0;
                        AddParticles(zombie.position, ORANGE, 10);
                    }
                }

                if (player.sawTimer <= 0) {
                    player.hasSaw = false;
                    AddParticles(player.position, ORANGE, 15);
                }
            }

            // NPC стрелок
            if (player.hasNPC) {
                player.npcAttackTimer -= deltaTime;

                if (player.npcAttackTimer <= 0) {
                    // Ищем ближайшего зомби
                    Zombie* closestZombie = nullptr;
                    float closestDistance = 500.0f;

                    for (auto& zombie : zombies) {
                        if (!zombie.active || zombie.playerIndex != i) continue;

                        Vector2 zombieCenter = { zombie.position.x + zombie.size.x / 2.0f, zombie.position.y + zombie.size.y / 2.0f };
                        Vector2 playerCenter = { player.position.x + player.size.x / 2.0f, player.position.y + player.size.y / 2.0f };
                        float distance = CalculateDistance(zombieCenter, playerCenter);

                        if (distance < closestDistance) {
                            closestDistance = distance;
                            closestZombie = &zombie;
                        }
                    }

                    if (closestZombie != nullptr) {
                        Vector2 bulletPos = { player.position.x + player.size.x / 2.0f, player.position.y + 20.0f };
                        Vector2 targetPos = { closestZombie->position.x + closestZombie->size.x / 2.0f,
                                            closestZombie->position.y + closestZombie->size.y / 2.0f };
                        Vector2 direction = { targetPos.x - bulletPos.x, targetPos.y - bulletPos.y };
                        direction = NormalizeVector(direction);

                        SpawnBullet(bulletPos, { direction.x * 10.0f, direction.y * 10.0f }, player.npcDamage, BLUE, i);
                        player.npcAttackTimer = 0.5f;

                        AddParticles(bulletPos, BLUE, 3);
                    }
                }
            }

            // Ракетница
            if (player.hasRocket && player.rocketCount > 0) {
                player.rocketTimer -= deltaTime;

                if (player.rocketTimer <= 0 && !zombies.empty()) {
                    Zombie* targetZombie = nullptr;
                    float bestScore = 0.0f;

                    for (auto& zombie : zombies) {
                        if (!zombie.active || zombie.playerIndex != i) continue;

                        Vector2 zombieCenter = { zombie.position.x + zombie.size.x / 2.0f, zombie.position.y + zombie.size.y / 2.0f };
                        Vector2 playerCenter = { player.position.x + player.size.x / 2.0f, player.position.y + player.size.y / 2.0f };
                        float distance = CalculateDistance(zombieCenter, playerCenter);

                        float score = (500.0f - distance) + (zombie.health * 0.5f);

                        if (score > bestScore) {
                            bestScore = score;
                            targetZombie = &zombie;
                        }
                    }

                    if (targetZombie != nullptr && targetZombie->active) {
                        Vector2 rocketPos = { player.position.x + player.size.x / 2.0f, player.position.y + 15.0f };
                        Vector2 targetPos = { targetZombie->position.x + targetZombie->size.x / 2.0f,
                                            targetZombie->position.y + targetZombie->size.y / 2.0f };
                        Vector2 direction = { targetPos.x - rocketPos.x, targetPos.y - rocketPos.y };
                        direction = NormalizeVector(direction);

                        SpawnBullet(rocketPos, { direction.x * 8.0f, direction.y * 8.0f }, 200, RED, i);
                        player.rocketCount--;
                        player.rocketTimer = 1.8f;

                        AddParticles(rocketPos, RED, 10);

                        // Взрывная волна ракеты
                        float explosionRadius = 120.0f;
                        Vector2 explosionCenter = targetPos;
                        for (auto& zombie : zombies) {
                            if (!zombie.active || zombie.playerIndex != i) continue;

                            Vector2 zombieCenter = { zombie.position.x + zombie.size.x / 2.0f, zombie.position.y + zombie.size.y / 2.0f };
                            float distance = CalculateDistance(explosionCenter, zombieCenter);

                            if (distance < explosionRadius) {
                                float damageMultiplier = 1.0f - (distance / explosionRadius);
                                zombie.health -= static_cast<int>(100 * damageMultiplier);
                                AddParticles(zombie.position, ORANGE, static_cast<int>(8 * damageMultiplier));
                            }
                        }

                        AddParticles(explosionCenter, ORANGE, 25, true);
                    }
                }
            }

            // Обновление комбо-таймера
            player.comboResetTimer -= deltaTime;
            if (player.comboResetTimer <= 0) {
                player.comboCount = 0;
            }

            // Обновление замедления
            if (player.isSlowed) {
                player.slowDownTimer -= deltaTime;
                if (player.slowDownTimer <= 0) {
                    player.isSlowed = false;
                    player.speed = player.baseSpeed + player.speedBoost; // Восстанавливаем скорость
                }
            }

            // Обновление таймера стикера
            player.stickerTimer -= deltaTime;
            if (player.stickerTimer <= 0) {
                player.currentSticker = "";
            }
        }

        // Обновление зомби с упрощенным ИИ
        UpdateZombies(deltaTime);

        // Система волн
        waveTimer -= deltaTime;

        if (waveTimer <= 0 || zombiesKilledInWave >= zombiesInCurrentWave) {
            StartNewWave();
        }

        // Спавн зомби
        zombieSpawnTimer += deltaTime;
        float spawnInterval = 1.5f;
        if (zombieSpawnTimer >= spawnInterval && zombiesInCurrentWave > 0) {
            SpawnZombie();
            zombieSpawnTimer = 0;
        }

        // Спавн power-up'ов
        powerUpSpawnTimer += deltaTime;
        if (powerUpSpawnTimer >= 8.0f) {
            SpawnPowerUp();
            powerUpSpawnTimer = 0;
        }

        // Обновление монет
        for (auto& coin : coins) {
            coin.position.y += 0.6f;
            coin.rotation += 0.05f;
            coin.bobOffset += 3.0f * deltaTime;
            coin.glowTimer += 5.0f * deltaTime;

            if (GetTime() - coin.spawnTime > 25.0f) {
                coin.active = false;
            }
        }

        // Обновление power-up'ов
        for (auto& powerUp : powerUps) {
            powerUp.rotation += 0.03f;
            powerUp.bobOffset += 2.0f * deltaTime;
            powerUp.glowTimer += 4.0f * deltaTime;
        }

        // Обновление пуль
        for (auto& bullet : bullets) {
            if (!bullet.active) continue;

            bullet.position.x += bullet.velocity.x;
            bullet.position.y += bullet.velocity.y;
            bullet.lifetime -= deltaTime;
            bullet.trailTimer += deltaTime;

            if (bullet.trailTimer >= 0.05f) {
                AddParticles(bullet.position, Fade(bullet.color, 0.7f), 1);
                bullet.trailTimer = 0.0f;
            }

            if (bullet.position.x < -100.0f || bullet.position.x > static_cast<float>(screenWidth) + 100.0f ||
                bullet.position.y < -100.0f || bullet.position.y > static_cast<float>(screenHeight) + 100.0f ||
                bullet.lifetime <= 0) {
                bullet.active = false;
            }
        }

        // Удаление неактивных объектов
        zombies.erase(std::remove_if(zombies.begin(), zombies.end(),
            [](const Zombie& z) { return !z.active; }), zombies.end());

        powerUps.erase(std::remove_if(powerUps.begin(), powerUps.end(),
            [](const PowerUp& p) { return !p.active; }), powerUps.end());

        coins.erase(std::remove_if(coins.begin(), coins.end(),
            [](const Coin& c) { return !c.active; }), coins.end());

        bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
            [](const Bullet& b) { return !b.active; }), bullets.end());

        // Проверка здоровья игроков
        for (const auto& player : players) {
            if (player.health <= 0) {
                gameState = GAME_OVER;
                break;
            }
        }

        CheckCollisions();
        UpdateParticles();
    }

    void DrawHealthBar(Vector2 position, Vector2 size, float healthRatio, Color color) {
        Rectangle background = { position.x, position.y, size.x, size.y };
        Rectangle healthBar = { position.x, position.y, size.x * healthRatio, size.y };

        // Градиентный фон
        DrawRectangleGradientV(background.x, background.y, background.width, background.height,
            Fade({ 30, 30, 30, 240 }, 0.9f), Fade({ 50, 50, 50, 240 }, 0.9f));

        // Градиентное здоровье
        Color endColor = {
            (unsigned char)(color.r * 0.7f),
            (unsigned char)(color.g * 0.7f),
            (unsigned char)(color.b * 0.7f),
            color.a
        };
        DrawRectangleGradientV(healthBar.x, healthBar.y, healthBar.width, healthBar.height, color, endColor);

        // Обводка
        DrawRectangleLinesEx(background, 2, { 80, 80, 80, 255 });

        if (healthRatio > 0) {
            DrawRectangleLinesEx(healthBar, 1, Fade(WHITE, 0.5f));
        }

        // Анимация пульсации при низком здоровье
        if (healthRatio < 0.3f) {
            float pulse = 0.5f + sinf(globalAnimationTimer * 10.0f) * 0.5f;
            DrawRectangleLinesEx(background, 2, Fade(RED, pulse));
        }
    }

    void DrawCar(Vector2 position, Vector2 size, Color color) {
        // Тень машины
        DrawRectangleRounded({ position.x + 4.0f, position.y + 4.0f, size.x, size.y }, 0.25f, 10, Fade(BLACK, 0.3f));

        // Основной кузов машины с градиентом
        Color darkColor = {
            (unsigned char)(color.r * 0.7f),
            (unsigned char)(color.g * 0.7f),
            (unsigned char)(color.b * 0.7f),
            color.a
        };
        DrawRectangleGradientV(position.x, position.y, size.x, size.y, color, darkColor);
        DrawRectangleRoundedLines({ position.x, position.y, size.x, size.y }, 0.25f, 10, 3, Fade(WHITE, 0.3f));

        // Верхняя часть (кабина) с градиентом
        Color cabinColor = Fade(color, 0.9f);
        Color cabinDark = {
            (unsigned char)(cabinColor.r * 0.8f),
            (unsigned char)(cabinColor.g * 0.8f),
            (unsigned char)(cabinColor.b * 0.8f),
            cabinColor.a
        };
        DrawRectangleGradientV(position.x + 8.0f, position.y + 5.0f, size.x - 16.0f, size.y * 0.4f, cabinColor, cabinDark);
        DrawRectangleRoundedLines({ position.x + 8.0f, position.y + 5.0f, size.x - 16.0f, size.y * 0.4f }, 0.3f, 8, 2, Fade(WHITE, 0.2f));

        // Окна с градиентом
        DrawRectangleGradientV(position.x + 12.0f, position.y + 8.0f, size.x - 24.0f, size.y * 0.3f,
            { 180, 220, 255, 200 }, { 150, 190, 235, 150 });

        // Фары с свечением
        float headlightGlow = 0.7f + sinf(globalAnimationTimer * 8.0f) * 0.3f;
        DrawCircle(position.x + 10.0f, position.y + 15.0f, 8.0f, Fade(YELLOW, 0.6f * headlightGlow));
        DrawCircle(position.x + size.x - 10.0f, position.y + 15.0f, 8.0f, Fade(YELLOW, 0.6f * headlightGlow));
        DrawRectangle(position.x + 5.0f, position.y + 8.0f, 10.0f, 6.0f, YELLOW);
        DrawRectangle(position.x + size.x - 15.0f, position.y + 8.0f, 10.0f, 6.0f, YELLOW);

        // Задние фонари
        DrawRectangle(position.x + 5.0f, position.y + size.y - 15.0f, 8.0f, 6.0f, RED);
        DrawRectangle(position.x + size.x - 13.0f, position.y + size.y - 15.0f, 8.0f, 6.0f, RED);

        // Колеса с детализацией
        DrawCircle(position.x + 18.0f, position.y + size.y - 8.0f, 12.0f, BLACK);
        DrawCircle(position.x + size.x - 18.0f, position.y + size.y - 8.0f, 12.0f, BLACK);
        DrawCircle(position.x + 18.0f, position.y + size.y - 8.0f, 8.0f, DARKGRAY);
        DrawCircle(position.x + size.x - 18.0f, position.y + size.y - 8.0f, 8.0f, DARKGRAY);
        DrawCircle(position.x + 18.0f, position.y + size.y - 8.0f, 4.0f, GRAY);
        DrawCircle(position.x + size.x - 18.0f, position.y + size.y - 8.0f, 4.0f, GRAY);
    }

    void DrawZombie(Vector2 position, Vector2 size, bool isBoss, Color color, int frame) {
        // Тень
        DrawRectangleRounded({ position.x + 3.0f, position.y + 3.0f, size.x, size.y }, 0.3f, 8, Fade(BLACK, 0.3f));

        if (isBoss) {
            // Тело босса с градиентом
            Color darkColor = {
                (unsigned char)(color.r * 0.7f),
                (unsigned char)(color.g * 0.7f),
                (unsigned char)(color.b * 0.7f),
                color.a
            };
            DrawRectangleGradientV(position.x, position.y, size.x, size.y, color, darkColor);
            DrawRectangleRoundedLines({ position.x, position.y, size.x, size.y }, 0.35f, 12, 4, Fade(WHITE, 0.2f));

            // Детали босса
            DrawRectangleRounded({ position.x + 10.0f, position.y + 15.0f, size.x - 20.0f, size.y - 40.0f }, 0.4f, 8, Fade(color, 0.8f));

            // Глазы с свечением
            float eyeGlow = 0.5f + sinf(globalAnimationTimer * 8.0f) * 0.5f;
            DrawCircle(position.x + 25.0f, position.y + 30.0f, 12.0f, Fade(RED, 0.8f * eyeGlow));
            DrawCircle(position.x + size.x - 25.0f, position.y + 30.0f, 12.0f, Fade(RED, 0.8f * eyeGlow));
            DrawCircle(position.x + 25.0f, position.y + 30.0f, 6.0f, YELLOW);
            DrawCircle(position.x + size.x - 25.0f, position.y + 30.0f, 6.0f, YELLOW);
            DrawCircle(position.x + 25.0f, position.y + 30.0f, 2.0f, WHITE);
            DrawCircle(position.x + size.x - 25.0f, position.y + 30.0f, 2.0f, WHITE);

            // Рот
            DrawRectangleRounded({ position.x + 30.0f, position.y + 60.0f, size.x - 60.0f, 15.0f }, 0.8f, 6, BLACK);

            // Рога
            DrawTriangle(
                { position.x + size.x / 2.0f, position.y - 15.0f },
                { position.x + size.x / 2.0f - 25.0f, position.y + 15.0f },
                { position.x + size.x / 2.0f + 25.0f, position.y + 15.0f },
                GOLD
            );

            // Детали на рогах
            DrawCircle(position.x + size.x / 2.0f, position.y, 8.0f, RED);
            DrawCircle(position.x + size.x / 2.0f - 15.0f, position.y + 8.0f, 5.0f, BLUE);
            DrawCircle(position.x + size.x / 2.0f + 15.0f, position.y + 8.0f, 5.0f, GREEN);
        }
        else {
            // Тело обычного зомби с градиентом
            Color darkColor = {
                (unsigned char)(color.r * 0.8f),
                (unsigned char)(color.g * 0.8f),
                (unsigned char)(color.b * 0.8f),
                color.a
            };
            DrawRectangleGradientV(position.x, position.y, size.x, size.y, color, darkColor);
            DrawRectangleRoundedLines({ position.x, position.y, size.x, size.y }, 0.3f, 8, 2, Fade(WHITE, 0.1f));

            // Глазы
            DrawCircle(position.x + 15.0f, position.y + 22.0f, 7.0f, BLACK);
            DrawCircle(position.x + size.x - 15.0f, position.y + 22.0f, 7.0f, BLACK);
            DrawCircle(position.x + 15.0f, position.y + 22.0f, 3.0f, WHITE);
            DrawCircle(position.x + size.x - 15.0f, position.y + 22.0f, 3.0f, WHITE);

            // Рот
            DrawRectangleRounded({ position.x + 12.0f, position.y + 40.0f, size.x - 24.0f, 8.0f }, 0.8f, 4, BLACK);

            // Одежда
            DrawRectangle(position.x + 8.0f, position.y + size.y - 20.0f, size.x - 16.0f, 4.0f, DARKGRAY);
            DrawRectangle(position.x + 8.0f, position.y + size.y - 12.0f, size.x - 16.0f, 3.0f, DARKGRAY);
        }
    }

    void DrawGame() {
        BeginDrawing();

        // ВАШ JPG ФОН
        DrawTexture(backgroundTexture, 0, 0, WHITE);

        // НОВОЕ: Финишная линия
        if (raceStarted) {
            for (int i = 0; i < 2; i++) {
                float roadLeft = (i == 0) ?
                    (static_cast<float>(screenWidth) - static_cast<float>(roadWidth)) / 4.0f :
                    (static_cast<float>(screenWidth) - static_cast<float>(roadWidth)) / 4.0f * 3.0f;

                Rectangle playerFinishLine = {
                    roadLeft,
                    finishLineY,
                    roadWidth / 2,
                    50.0f
                };

                float pulse = 0.5f + sinf(globalAnimationTimer * 8.0f) * 0.5f;
                DrawRectangleRec(playerFinishLine, Fade(BLUE, pulse));
                DrawRectangleLinesEx(playerFinishLine, 3, WHITE);

                // Текст "FINISH"
                if (finishLineY > 0 && finishLineY < screenHeight) {
                    DrawTextPro(mainFont, "FINISH",
                        { roadLeft + roadWidth / 4, finishLineY + 25 },
                        { MeasureTextEx(mainFont, "FINISH", 24, 1).x / 2, 12 },
                        0, 24, 1, WHITE);
                }
            }
        }

        // Монеты с улучшенной графикой
        for (const auto& coin : coins) {
            if (!coin.active) continue;

            float pulse = 0.6f + sinf(coin.glowTimer) * 0.4f;
            float bob = sinf(coin.bobOffset) * 3.0f;

            // Внешний круг с градиентом
            DrawCircleGradient(coin.position.x + coin.size.x / 2.0f,
                coin.position.y + coin.size.y / 2.0f + bob,
                coin.size.x / 2.0f,
                Fade(GOLD, pulse),
                Fade(ORANGE, pulse * 0.7f));

            // Внутренний круг
            DrawCircle(coin.position.x + coin.size.x / 2.0f,
                coin.position.y + coin.size.y / 2.0f + bob,
                coin.size.x / 3.0f, YELLOW);

            // Блеск
            DrawCircle(coin.position.x + coin.size.x / 2.0f + cosf(coin.rotation) * 3.0f,
                coin.position.y + coin.size.y / 2.0f + sinf(coin.rotation) * 3.0f + bob,
                coin.size.x / 6.0f, Fade(WHITE, 0.8f));

            // Обводка
            DrawCircleLines(coin.position.x + coin.size.x / 2.0f,
                coin.position.y + coin.size.y / 2.0f + bob,
                coin.size.x / 2.0f, Fade(ORANGE, 0.8f));
        }

        // Power-up'ы с улучшенной графикой
        for (const auto& powerUp : powerUps) {
            if (!powerUp.active) continue;

            float timeAlive = static_cast<float>(GetTime()) - powerUp.spawnTime;
            float pulse = 0.5f + sinf(powerUp.glowTimer) * 0.5f;
            float bob = sinf(powerUp.bobOffset) * 5.0f;
            Color baseColor = GetPowerUpColor(powerUp.type);
            Color pulseColor = Fade(baseColor, 0.7f + pulse * 0.3f);

            // Свечение
            DrawCircle(powerUp.position.x + powerUp.size.x / 2.0f,
                powerUp.position.y + powerUp.size.y / 2.0f + bob,
                powerUp.size.x / 2.0f + 6.0f, Fade(pulseColor, 0.3f));

            // Основная форма
            DrawRectanglePro({ powerUp.position.x, powerUp.position.y + bob, powerUp.size.x, powerUp.size.y },
                { powerUp.size.x / 2.0f, powerUp.size.y / 2.0f }, powerUp.rotation, baseColor);

            // Обводка
            DrawRectanglePro({ powerUp.position.x, powerUp.position.y + bob, powerUp.size.x, powerUp.size.y },
                { powerUp.size.x / 2.0f, powerUp.size.y / 2.0f }, powerUp.rotation, Fade(WHITE, 0.8f));

            // Иконки для power-up'ов
            const char* icon = "";
            Color iconColor = WHITE;
            switch (powerUp.type) {
            case 0: icon = "H"; iconColor = RED; break;
            case 1: icon = "N"; iconColor = ORANGE; break;
            case 2: icon = "C"; iconColor = GOLD; break;
            case 3: icon = "S"; iconColor = BLUE; break;
            case 5: icon = "W"; iconColor = ORANGE; break;
            case 6: icon = "A"; iconColor = SKYBLUE; break;
            case 7: icon = "S"; iconColor = ORANGE; break;
            case 8: icon = "G"; iconColor = BLUE; break;
            case 9: icon = "R"; iconColor = RED; break;
            }

            DrawTextPro(boldFont, icon,
                { powerUp.position.x + powerUp.size.x / 2.0f, powerUp.position.y + powerUp.size.y / 2.0f + bob },
                { 8.0f, 12.0f }, -powerUp.rotation * 180.0f / 3.14159f, 20.0f, 1.0f, iconColor);
        }

        // Зомби
        for (const auto& zombie : zombies) {
            if (!zombie.active) continue;

            DrawZombie(zombie.position, zombie.size, zombie.isBoss, zombie.color, zombie.frame);

            // Полоска здоровья
            if (zombie.health < zombie.maxHealth) {
                float healthRatio = static_cast<float>(zombie.health) / static_cast<float>(zombie.maxHealth);
                Color healthColor = zombie.isBoss ? RED : (healthRatio > 0.6f ? GREEN : (healthRatio > 0.3f ? YELLOW : RED));
                DrawHealthBar(
                    { zombie.position.x, zombie.position.y - 20.0f },
                    { zombie.size.x, 8.0f },
                    healthRatio,
                    healthColor
                );
            }

            // Иконка монеты над зомби с монетой
            if (zombie.hasCoin) {
                float coinPulse = 0.5f + sinf(globalAnimationTimer * 10.0f) * 0.5f;
                DrawCircle(zombie.position.x + zombie.size.x / 2.0f, zombie.position.y - 35.0f, 6.0f, Fade(GOLD, coinPulse));
                DrawCircleLines(zombie.position.x + zombie.size.x / 2.0f, zombie.position.y - 35.0f, 6.0f, YELLOW);
            }
        }

        // Пули с эффектом следа
        for (const auto& bullet : bullets) {
            if (!bullet.active) continue;

            // След от пули
            for (int i = 0; i < 3; i++) {
                float lifeRatio = 1.0f - static_cast<float>(i) / 3.0f;
                Vector2 trailPos = {
                    bullet.position.x - bullet.velocity.x * 0.1f * static_cast<float>(i),
                    bullet.position.y - bullet.velocity.y * 0.1f * static_cast<float>(i)
                };
                DrawCircleV(trailPos, 3.0f * lifeRatio, Fade(bullet.color, 0.5f * lifeRatio));
            }

            // Основная пуля
            DrawRectanglePro({ bullet.position.x, bullet.position.y, 14.0f, 7.0f },
                { 7.0f, 3.5f }, bullet.rotation * 180.0f / 3.14159f + 90.0f, bullet.color);

            // Яркое ядро пули
            DrawRectanglePro({ bullet.position.x, bullet.position.y, 8.0f, 4.0f },
                { 4.0f, 2.0f }, bullet.rotation * 180.0f / 3.14159f + 90.0f, YELLOW);
        }

        // Игроки
        for (int i = 0; i < players.size(); i++) {
            const auto& player = players[i];
            Color carColor = player.color;
            if (player.isInvincible && ((int)(globalAnimationTimer * 12.0f) % 2 == 0)) {
                carColor = Fade(carColor, 0.4f);
            }

            // Эффект замедления
            if (player.isSlowed) {
                float pulse = 0.5f + sinf(globalAnimationTimer * 15.0f) * 0.5f;
                DrawCircleLines(player.position.x + player.size.x / 2.0f,
                    player.position.y + player.size.y / 2.0f,
                    player.size.x / 2.0f + 20.0f, Fade(BLUE, 0.7f * pulse));
            }

            // Щит
            if (player.hasShield) {
                float shieldPulse = 0.5f + sinf(globalAnimationTimer * 10.0f) * 0.5f;
                DrawCircleLines(player.position.x + player.size.x / 2.0f,
                    player.position.y + player.size.y / 2.0f,
                    player.size.x / 2.0f + 15.0f, Fade(SKYBLUE, 0.7f * shieldPulse));
                DrawCircleLines(player.position.x + player.size.x / 2.0f,
                    player.position.y + player.size.y / 2.0f,
                    player.size.x / 2.0f + 12.0f, Fade(BLUE, 0.9f * shieldPulse));
            }

            // Визуализация оружия
            if (player.hasWeapon) {
                DrawRectangleGradientH(player.position.x + player.size.x / 2.0f - 18.0f,
                    player.position.y - 12.0f, 36.0f, 12.0f, ORANGE, ORANGE);
                // Дуло оружия
                DrawRectangle(player.position.x + player.size.x / 2.0f - 2.0f,
                    player.position.y - 20.0f, 4.0f, 10.0f, DARKGRAY);
            }

            // Визуализация базового оружия (всегда видно)
            if (player.hasBasicWeapon) {
                DrawRectangleGradientH(player.position.x + player.size.x / 2.0f - 15.0f,
                    player.position.y - 8.0f, 30.0f, 8.0f, YELLOW, YELLOW);
                // Дуло базового оружия
                DrawRectangle(player.position.x + player.size.x / 2.0f - 1.0f,
                    player.position.y - 15.0f, 2.0f, 8.0f, DARKGRAY);
            }

            // Визуализация брони
            if (player.hasArmor) {
                float armorPulse = 0.5f + sinf(globalAnimationTimer * 6.0f) * 0.5f;
                DrawRectangleLinesEx({ player.position.x - 8.0f, player.position.y - 8.0f,
                                     player.size.x + 16.0f, player.size.y + 16.0f }, 4.0f, Fade(BLUE, armorPulse));
                // Узоры на броне
                DrawRectangleLinesEx({ player.position.x - 4.0f, player.position.y - 4.0f,
                                     player.size.x + 8.0f, player.size.y + 8.0f }, 2.0f, Fade(SKYBLUE, armorPulse));
            }

            // Визуализация ракетницы
            if (player.hasRocket && player.rocketCount > 0) {
                DrawTextEx(smallFont, TextFormat("ROCKETS: %d", player.rocketCount),
                    { player.position.x, player.position.y - 35.0f }, 18.0f, 1.0f, RED);
            }

            // ВЫБИРАЕМ ТЕКСТУРУ В ЗАВИСИМОСТИ ОТ ИГРОКА
            Texture2D currentTexture = (i == 0) ? player1Texture : player2Texture;

            // РИСУЕМ ТЕКСТУРУ
            DrawTexturePro(currentTexture,
                { 0, 0, (float)currentTexture.width, (float)currentTexture.height },
                { player.position.x, player.position.y, player.size.x, player.size.y },
                { 0, 0 }, 0.0f, RAYWHITE);

            // Отображение стикера-издевательства
            if (player.currentSticker != "" && player.stickerTimer > 0) {
                Vector2 stickerPos = {
                    player.position.x + player.size.x / 2.0f,
                    player.position.y - 50.0f
                };

                // Фон стикера
                DrawRectangleRounded({ stickerPos.x - 100, stickerPos.y - 15, 200, 30 }, 0.3f, 8, Fade(BLACK, 0.8f));
                DrawRectangleRoundedLines({ stickerPos.x - 100, stickerPos.y - 15, 200, 30 }, 0.3f, 8, 2, player.color);

                // Текст стикера
                DrawTextPro(smallFont, player.currentSticker.c_str(), stickerPos,
                    { MeasureTextEx(smallFont, player.currentSticker.c_str(), 16, 1).x / 2, 8 },
                    0, 16, 1, WHITE);
            }

            // Отображение комбо
            if (player.comboCount >= 3) {
                Vector2 comboPos = {
                    player.position.x + player.size.x / 2.0f,
                    player.position.y - 80.0f
                };

                DrawTextPro(smallFont, TextFormat("COMBO x%d!", player.comboCount), comboPos,
                    { MeasureTextEx(smallFont, TextFormat("COMBO x%d!", player.comboCount), 20, 1).x / 2, 10 },
                    0, 20, 1, ORANGE);
            }

            // НОВОЕ: Отображение позиции для финишировавших игроков
            if (player.finished) {
                Vector2 finishPos = {
                    player.position.x + player.size.x / 2.0f,
                    player.position.y - 100.0f
                };

                const char* positionText = "";
                Color positionColor = WHITE;

                switch (player.finishPosition) {
                case 1: positionText = "1ST PLACE!"; positionColor = GOLD; break;
                case 2: positionText = "2ND PLACE"; positionColor = BLUE; break;
                }

                DrawTextPro(boldFont, positionText, finishPos,
                    { MeasureTextEx(boldFont, positionText, 24, 1).x / 2, 12 },
                    0, 24, 1, positionColor);
            }
        }

        // Магнитное поле (визуализация)
        if (magnetRadius > baseMagnetRadius) {
            for (const auto& player : players) {
                float magnetPulse = 0.3f + sinf(globalAnimationTimer * 6.0f) * 0.2f;
                DrawCircleLines(player.position.x + player.size.x / 2.0f,
                    player.position.y + player.size.y / 2.0f,
                    magnetRadius, Fade(PURPLE, 0.2f * magnetPulse));

                // Внутреннее кольцо
                DrawCircleLines(player.position.x + player.size.x / 2.0f,
                    player.position.y + player.size.y / 2.0f,
                    magnetRadius * 0.7f, Fade(MAGENTA, 0.3f * magnetPulse));
            }
        }

        // Частицы с улучшенной графикой
        for (const auto& particle : particles) {
            float lifeRatio = particle.life / particle.maxLife;
            float size = particle.size * lifeRatio;
            Color particleColor = LerpColor(particle.color, particle.endColor, 1.0f - lifeRatio);

            // Свечение для больших частиц
            if (size > 3.0f) {
                DrawCircleV(particle.position, size * 1.5f, Fade(particle.color, 0.3f * lifeRatio));
            }

            // Основная частица
            DrawCircleV(particle.position, size, particleColor);

            // Вращение для эффекта искр
            if (particle.size > 2.0f) {
                DrawCircleLines(particle.position.x, particle.position.y, size, Fade(WHITE, 0.5f * lifeRatio));
            }
        }

        // HUD
        DrawHUD();

        // Состояния игры
        if (gameState == PAUSED) DrawPauseScreen();
        if (gameState == FINISHED) DrawFinishScreen();
        if (gameState == GAME_OVER) DrawGameOverScreen();

        EndDrawing();
    }

    // Вспомогательная функция для градиентных кругов
    void DrawCircleGradient(int centerX, int centerY, float radius, Color color1, Color color2) {
        for (float r = radius; r > 0; r -= 1.0f) {
            float t = r / radius;
            Color color = LerpColor(color2, color1, t);
            DrawCircle(centerX, centerY, r, color);
        }
    }

    // Красивое отображение текста с выравниванием
    void DrawTextWithShadow(Font font, const char* text, Vector2 position, float fontSize, float spacing, Color color, int shadowOffset = 2) {
        Vector2 textSize = MeasureTextEx(font, text, fontSize, spacing);
        Vector2 centeredPosition = { position.x - textSize.x / 2, position.y - textSize.y / 2 };

        // Тень
        DrawTextEx(font, text, { centeredPosition.x + static_cast<float>(shadowOffset), centeredPosition.y + static_cast<float>(shadowOffset) }, fontSize, spacing, Fade(BLACK, 0.5f));
        // Основной текст
        DrawTextEx(font, text, centeredPosition, fontSize, spacing, color);
    }

    void DrawTextWithOutline(Font font, const char* text, Vector2 position, float fontSize, float spacing, Color color, Color outlineColor, int outlineSize = 1) {
        Vector2 textSize = MeasureTextEx(font, text, fontSize, spacing);
        Vector2 centeredPosition = { position.x - textSize.x / 2, position.y - textSize.y / 2 };

        // Обводка
        for (int x = -outlineSize; x <= outlineSize; x++) {
            for (int y = -outlineSize; y <= outlineSize; y++) {
                if (x != 0 || y != 0) {
                    DrawTextEx(font, text, { centeredPosition.x + static_cast<float>(x), centeredPosition.y + static_cast<float>(y) }, fontSize, spacing, outlineColor);
                }
            }
        }
        // Основной текст
        DrawTextEx(font, text, centeredPosition, fontSize, spacing, color);
    }

    void DrawHUD() {
        // HUD для двух игроков
        for (int i = 0; i < players.size(); i++) {
            const auto& player = players[i];
            float hudX = (i == 0) ? 10.0f : static_cast<float>(screenWidth) - 410.0f;

            // Основная панель HUD с градиентом
            DrawRectangleGradientV(hudX, 10, 400, 200, Fade({ 20, 20, 30, 240 }, 0.9f), Fade({ 40, 40, 50, 240 }, 0.9f));
            DrawRectangleRoundedLines({ hudX, 10.0f, 400.0f, 200.0f }, 0.1f, 8, 3, player.color);

            // Заголовок игрока
            const char* playerName = (i == 0) ? "PLAYER 1 (RED)" : "PLAYER 2 (BLUE)";
            DrawTextWithShadow(smallFont, playerName, { hudX + 200.0f, 25.0f }, 20.0f, 1.0f, player.color);

            // Здоровье игрока
            DrawTextWithShadow(smallFont, "HEALTH:", { hudX + 60.0f, 50.0f }, 18.0f, 1.0f, WHITE);
            DrawHealthBar({ hudX + 120.0f, 53.0f }, { 150.0f, 12.0f }, static_cast<float>(player.health) / static_cast<float>(player.maxHealth),
                (player.health < 30) ? RED : GREEN);
            DrawTextWithShadow(smallFont, TextFormat("%d/%d", player.health, player.maxHealth), { hudX + 280.0f, 50.0f }, 16.0f, 1.0f, WHITE);

            // Скорость и патроны
            DrawTextWithShadow(smallFont, TextFormat("SPEED: %.1f", player.speed), { hudX + 60.0f, 75.0f }, 16.0f, 1.0f, WHITE);
            DrawTextWithShadow(smallFont, TextFormat("AMMO: %d", player.ammo), { hudX + 200.0f, 75.0f }, 16.0f, 1.0f,
                (player.ammo > 0) ? GREEN : RED);

            // Очки и монеты
            DrawTextWithShadow(smallFont, TextFormat("SCORE: %d", player.score), { hudX + 60.0f, 100.0f }, 16.0f, 1.0f, WHITE);
            DrawTextWithShadow(smallFont, TextFormat("COINS: %d", player.coins), { hudX + 200.0f, 100.0f }, 16.0f, 1.0f, GOLD);

            // Убийства зомби
            DrawTextWithShadow(smallFont, TextFormat("ZOMBIES: %d", player.zombiesKilled), { hudX + 60.0f, 125.0f }, 16.0f, 1.0f, WHITE);

            // Комбо
            if (player.comboCount >= 3) {
                DrawTextWithShadow(smallFont, TextFormat("COMBO: x%d", player.comboCount), { hudX + 200.0f, 125.0f }, 16.0f, 1.0f, ORANGE);
            }

            // Бонус скорости
            DrawTextWithShadow(smallFont, TextFormat("SPEED BONUS: +%.1f", player.speedBoost), { hudX + 60.0f, 150.0f }, 14.0f, 1.0f,
                (player.speedBoost > 0) ? GREEN : RED);

            // Бонусы
            int yOffset = 170;
            if (player.nitroTimer > 0) {
                DrawTextWithShadow(smallFont, TextFormat("NITRO: %.1fs", player.nitroTimer), { hudX + 60.0f, static_cast<float>(yOffset) }, 14.0f, 1.0f, ORANGE);
                yOffset += 20;
            }
            if (player.hasShield) {
                DrawTextWithShadow(smallFont, TextFormat("SHIELD: %.1fs", player.shieldTimer), { hudX + 60.0f, static_cast<float>(yOffset) }, 14.0f, 1.0f, BLUE);
                yOffset += 20;
            }
            if (player.isSlowed) {
                DrawTextWithShadow(smallFont, TextFormat("SLOWED: %.1fs", player.slowDownTimer), { hudX + 60.0f, static_cast<float>(yOffset) }, 14.0f, 1.0f, BLUE);
                yOffset += 20;
            }
        }

        float progressWidth = 200.0f;
        float progressX = screenWidth - progressWidth - 20.0f;
        float progressY = 20.0f;

        // Фон шкалы прогресса
        DrawRectangle(progressX, progressY, progressWidth, 25, Fade(BLACK, 0.7f));
        DrawRectangleLines(progressX, progressY, progressWidth, 25, WHITE);

        // Прогресс игрока
        for (int i = 0; i < players.size(); i++) {
            const auto& player = players[i];
            float playerProgress = player.raceProgress;
            Color progressColor = (i == 0) ? RED : BLUE;

            // Полоска прогресса
            DrawRectangle(progressX + 2, progressY + 2 + i * 10, progressWidth * playerProgress - 4, 8, progressColor);

            // Текст
            if (!player.finished) {
                DrawTextEx(smallFont, TextFormat("P%d: %dM", i + 1, (int)((1.0f - playerProgress) * 5.0f)),
                    Vector2{ progressX + 5, progressY + 5 + i * 10 }, 12.0f, 1.0f, WHITE);
            }
            else {
                const char* positionText = (player.finishPosition == 1) ? "1ST!" : "2ND";
                DrawTextEx(smallFont, TextFormat("P%d: %s", i + 1, positionText),
                    Vector2{ progressX + 5, progressY + 5 + i * 10 }, 12.0f, 1.0f,
                    (player.finishPosition == 1) ? GOLD : BLUE);
            }
        }

        // Заголовок шкалы
        DrawTextEx(smallFont, "DISTANCE TO FINISH:", Vector2{ progressX, progressY - 20 }, 14.0f, 1.0f, YELLOW);

        // Таймер гонки
        if (raceStarted && gameState == PLAYING) {
            DrawTextWithShadow(mainFont, TextFormat("TIME: %.1fs", raceTimer),
                { static_cast<float>(screenWidth) / 2.0f, screenHeight - 120.0f }, 24.0f, 1.0f, WHITE);
        }

        // Управление
        DrawTextWithShadow(smallFont, "PLAYER 1: WASD - Move, W/S - Forward/Back, SPACE - Shoot", { static_cast<float>(screenWidth) / 2.0f, 20.0f }, 16.0f, 1.0f, RED);
        DrawTextWithShadow(smallFont, "PLAYER 2: ARROWS - Move, UP/DOWN - Forward/Back, RCTRL - Shoot", { static_cast<float>(screenWidth) / 2.0f, 45.0f }, 16.0f, 1.0f, BLUE);
    }

    void DrawPauseScreen() {
        DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.7f));

        DrawTextWithOutline(titleFont, "RACE PAUSED",
            { static_cast<float>(screenWidth) / 2.0f, static_cast<float>(screenHeight) / 2.0f - 100.0f }, 48.0f, 1.0f, YELLOW, BLACK);

        DrawTextWithShadow(mainFont, "Press ESC to resume",
            { static_cast<float>(screenWidth) / 2.0f, static_cast<float>(screenHeight) / 2.0f }, 28.0f, 1.0f, WHITE);
        DrawTextWithShadow(mainFont, "Press M to quit to menu",
            { static_cast<float>(screenWidth) / 2.0f, static_cast<float>(screenHeight) / 2.0f + 50.0f }, 28.0f, 1.0f, WHITE);
    }

    void DrawFinishScreen() {
        DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.8f));

        // Определяем победителя
        int winnerIndex = 0;
        if (players.size() > 1) {
            winnerIndex = (players[0].finishPosition == 1) ? 0 : 1;
        }

        DrawTextWithOutline(titleFont, "RACE FINISHED!",
            { static_cast<float>(screenWidth) / 2.0f, static_cast<float>(screenHeight) / 2.0f - 200.0f }, 48.0f, 1.0f, GOLD, BLACK);

        DrawTextWithOutline(mainFont, TextFormat("WINNER: PLAYER %d!", winnerIndex + 1),
            { static_cast<float>(screenWidth) / 2.0f, static_cast<float>(screenHeight) / 2.0f - 120.0f }, 36.0f, 1.0f, players[winnerIndex].color, WHITE);

        // Время гонки
        DrawTextWithShadow(mainFont, TextFormat("RACE TIME: %.2f seconds", raceTimer),
            { static_cast<float>(screenWidth) / 2.0f, static_cast<float>(screenHeight) / 2.0f - 60.0f }, 24.0f, 1.0f, WHITE);

        // Статистика игроков
        for (int i = 0; i < players.size(); i++) {
            const auto& player = players[i];
            float statY = static_cast<float>(screenHeight) / 2.0f - 20.0f + i * 80.0f;

            const char* positionText = (player.finishPosition == 1) ? "1ST PLACE" : "2ND PLACE";
            Color positionColor = (player.finishPosition == 1) ? GOLD : BLUE;

            DrawTextWithShadow(mainFont, TextFormat("Player %d: %s", i + 1, positionText),
                { static_cast<float>(screenWidth) / 2.0f, statY }, 24.0f, 1.0f, positionColor);
            DrawTextWithShadow(smallFont, TextFormat("Score: %d | Zombies: %d | Coins: %d",
                player.score, player.zombiesKilled, player.coins),
                { static_cast<float>(screenWidth) / 2.0f, statY + 30.0f }, 18.0f, 1.0f, WHITE);
        }

        DrawTextWithShadow(mainFont, "Press SPACE to play again",
            { static_cast<float>(screenWidth) / 2.0f, static_cast<float>(screenHeight) / 2.0f + 150.0f }, 28.0f, 1.0f, YELLOW);
        DrawTextWithShadow(mainFont, "Press M to main menu",
            { static_cast<float>(screenWidth) / 2.0f, static_cast<float>(screenHeight) / 2.0f + 200.0f }, 28.0f, 1.0f, YELLOW);
    }

    void DrawGameOverScreen() {
        DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.8f));

        DrawTextWithOutline(titleFont, "GAME OVER",
            { static_cast<float>(screenWidth) / 2.0f, static_cast<float>(screenHeight) / 2.0f - 150.0f }, 48.0f, 1.0f, RED, WHITE);

        // Показываем статистику обоих игроков
        for (int i = 0; i < players.size(); i++) {
            const auto& player = players[i];
            float statY = static_cast<float>(screenHeight) / 2.0f - 80.0f + i * 60.0f;

            DrawTextWithShadow(mainFont, TextFormat("Player %d: %d points", i + 1, player.score),
                { static_cast<float>(screenWidth) / 2.0f, statY }, 24.0f, 1.0f, player.color);
        }

        DrawTextWithShadow(mainFont, "Press SPACE to restart",
            { static_cast<float>(screenWidth) / 2.0f, static_cast<float>(screenHeight) / 2.0f + 150.0f }, 28.0f, 1.0f, YELLOW);
        DrawTextWithShadow(mainFont, "Press M for main menu",
            { static_cast<float>(screenWidth) / 2.0f, static_cast<float>(screenHeight) / 2.0f + 200.0f }, 28.0f, 1.0f, YELLOW);
    }

    void DrawMenu() {
        BeginDrawing();
        ClearBackground({ 20, 20, 30, 255 });

        // Анимированный фон
        for (int i = 0; i < 20; i++) {
            float pulse = 0.5f + sinf(globalAnimationTimer * 2.0f + i * 0.5f) * 0.5f;
            DrawCircle(screenWidth * i / 20, screenHeight / 2, 50 + i * 10, Fade(DARKBLUE, 0.1f * pulse));
        }

        // Заголовок с эффектом
        DrawTextWithOutline(titleFont, "ZOMBIE ROAD",
            { static_cast<float>(screenWidth) / 2.0f, 100.0f }, 64.0f, 1.0f, RED, BLACK, 2);
        DrawTextWithOutline(titleFont, "RACE DUEL",
            { static_cast<float>(screenWidth) / 2.0f, 180.0f }, 64.0f, 1.0f, ORANGE, BLACK, 2);

        // Статистика игроков
        for (int i = 0; i < players.size(); i++) {
            const auto& player = players[i];
            float statX = (i == 0) ? static_cast<float>(screenWidth) / 4.0f : static_cast<float>(screenWidth) * 3.0f / 4.0f;

            DrawRectangleGradientV(statX - 150, 260, 300, 100,
                Fade({ 30, 30, 40, 240 }, 0.9f), Fade({ 50, 50, 60, 240 }, 0.9f));
            DrawRectangleRoundedLines({ statX - 150.0f, 260.0f, 300.0f, 100.0f }, 0.1f, 8, 3, player.color);

            DrawTextWithShadow(mainFont, TextFormat("PLAYER %d", i + 1),
                { statX, 280.0f }, 24.0f, 1.0f, player.color);
            DrawTextWithShadow(mainFont, TextFormat("Coins: %d", player.coins),
                { statX, 310.0f }, 20.0f, 1.0f, GOLD);
            DrawTextWithShadow(mainFont, TextFormat("Score: %d", player.score),
                { statX, 335.0f }, 20.0f, 1.0f, WHITE);
        }

        // Кнопки меню
        Color buttonColor = Fade(BLUE, 0.8f);
        Color buttonHover = Fade(SKYBLUE, 0.8f);

        // Кнопка начала гонки
        Rectangle playButton = { static_cast<float>(screenWidth) / 2.0f - 100.0f, 400.0f, 200.0f, 60.0f };
        bool playHover = CheckCollisionPointRec(GetMousePosition(), playButton);
        DrawRectangleRounded(playButton, 0.3f, 8, playHover ? buttonHover : buttonColor);
        DrawTextWithOutline(mainFont, "START RACE",
            { static_cast<float>(screenWidth) / 2.0f, 415.0f }, 28.0f, 1.0f, WHITE, BLACK);

        // Кнопка выхода
        Rectangle exitButton = { static_cast<float>(screenWidth) / 2.0f - 100.0f, 480.0f, 200.0f, 60.0f };
        bool exitHover = CheckCollisionPointRec(GetMousePosition(), exitButton);
        DrawRectangleRounded(exitButton, 0.3f, 8, exitHover ? Fade(RED, 0.8f) : Fade(MAROON, 0.8f));
        DrawTextWithOutline(mainFont, "EXIT",
            { static_cast<float>(screenWidth) / 2.0f, 495.0f }, 28.0f, 1.0f, WHITE, BLACK);

        // Описание гонки
        DrawTextWithShadow(smallFont, "RACE TO THE FINISH LINE! AVOID ZOMBIES AND SHOOT YOUR WAY THROUGH!",
            { static_cast<float>(screenWidth) / 2.0f, 580.0f }, 18.0f, 1.0f, YELLOW);

        // Управление
        DrawTextWithShadow(smallFont, "PLAYER 1: WASD - Move, W/S - Forward/Back, SPACE - Shoot",
            { static_cast<float>(screenWidth) / 2.0f, 610.0f }, 18.0f, 1.0f, RED);
        DrawTextWithShadow(smallFont, "PLAYER 2: ARROWS - Move, UP/DOWN - Forward/Back, RCTRL - Shoot",
            { static_cast<float>(screenWidth) / 2.0f, 640.0f }, 18.0f, 1.0f, BLUE);
        DrawTextWithShadow(smallFont, "ESC: Pause | M: Menu",
            { static_cast<float>(screenWidth) / 2.0f, 670.0f }, 18.0f, 1.0f, GRAY);

        EndDrawing();
    }

    void UpdateMenu() {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Rectangle playButton = { static_cast<float>(screenWidth) / 2.0f - 100.0f, 400.0f, 200.0f, 60.0f };
            Rectangle exitButton = { static_cast<float>(screenWidth) / 2.0f - 100.0f, 480.0f, 200.0f, 60.0f };

            if (CheckCollisionPointRec(GetMousePosition(), playButton)) {
                StartRace();
            }
            else if (CheckCollisionPointRec(GetMousePosition(), exitButton)) {
                CloseWindow();
            }
        }
    }

    // НОВАЯ ФУНКЦИЯ: Начало гонки
    void StartRace() {
        InitializePlayers();
        ApplyUpgrades();

        zombies.clear();
        powerUps.clear();
        particles.clear();
        coins.clear();
        bullets.clear();

        currentWave = 1;
        waveTimer = waveDuration;
        zombiesInCurrentWave = 45;
        zombiesKilledInWave = 0;

        // Сброс параметров гонки
        raceStarted = true;
        raceTimer = 0.0f;
        playersFinished = 0;
        finishLineY = -5000.0f;

        gameState = PLAYING;
    }

    void Update() {
        globalAnimationTimer += GetFrameTime();

        // Глобальное управление
        if (IsKeyPressed(KEY_ESCAPE)) {
            if (gameState == PLAYING) gameState = PAUSED;
            else if (gameState == PAUSED) gameState = PLAYING;
        }

        if (IsKeyPressed(KEY_M)) {
            if (gameState == PLAYING || gameState == PAUSED || gameState == FINISHED || gameState == GAME_OVER) {
                gameState = MENU;
            }
        }

        if (IsKeyPressed(KEY_SPACE)) {
            if (gameState == FINISHED || gameState == GAME_OVER) {
                StartRace();
            }
        }

        switch (gameState) {
        case MENU:
            UpdateMenu();
            DrawMenu();
            break;
        case PLAYING:
            UpdateGame();
            DrawGame();
            break;
        case PAUSED:
            DrawGame();
            DrawPauseScreen();
            break;
        case FINISHED:
            DrawGame();
            DrawFinishScreen();
            break;
        case GAME_OVER:
            DrawGame();
            DrawGameOverScreen();
            break;
        }
    }
};

int main() {
    Game game;
    game.Run();
    return 0;
}