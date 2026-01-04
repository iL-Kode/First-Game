#include "Play.h"
#include "Game.h"
#include "GameOver.h"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>

Play::Play(Game* game, int mapNumber) : State(game), currentMap(mapNumber) 
{

    /**
     * @brief load in all textures 
     */
    loadTextures();
    backgroundTexture.loadFromFile("assets/maps/testMap.png");
    backgroundSprite.setTexture(backgroundTexture);

    sf::Vector2u texSize = backgroundTexture.getSize();
    sf::Vector2u winSize = {1024, 768};
    
    /**
     * @note getting the proper scaling for background
     */
    backgroundSprite.setScale(static_cast<float>(winSize.x) / texSize.x, 
                              static_cast<float>(winSize.y) / texSize.y);
    
    map.loadTiles("assets/tiles");
    map.loadMap("assets/maps/map1.txt");

    loadMap(mapNumber);
    
    font.loadFromFile("assets/font/RobotoSlab.ttf");
    timerText.setFont(font);
    timerText.setCharacterSize(30);
    timerText.setFillColor(sf::Color::White);
    timerText.setPosition(10.f, 10.f);

    healthText.setFont(font);
    healthText.setCharacterSize(25);
    healthText.setFillColor(sf::Color::White);
    healthText.setPosition(10.f, 50.f);

    healthBarBg.setSize(sf::Vector2f(200.f, 20.f));
    healthBarBg.setPosition(10.f, 85.f);
    healthBarBg.setFillColor(sf::Color(50, 50, 50));
    healthBarBg.setOutlineColor(sf::Color::White);
    healthBarBg.setOutlineThickness(2.f);

    healthBar.setSize(sf::Vector2f(200.f, 20.f));
    healthBar.setPosition(10.f, 85.f);
    healthBar.setFillColor(sf::Color::Green);
    


}

void Play::loadTextures()
{
    projectileTexture.loadFromFile("assets/projectile/fireBall.png");

    playerLeftTexture.loadFromFile("assets/player/playerLeft.png");
    playerRightTexture.loadFromFile("assets/player/playerRight.png");
    playerUpTexture.loadFromFile("assets/player/playerUp.png");
    playerDownTexture.loadFromFile("assets/player/playerDown.png");
    playerDeadTexture.loadFromFile("assets/player/playerDead.png");

    femaleOrcLeftTexture.loadFromFile("assets/femaleGoblin/femaleGoblinLeft.png");
    femaleOrcRightTexture.loadFromFile("assets/femaleGoblin/femaleGoblinRight.png");
    femaleOrcUpTexture.loadFromFile("assets/femaleGoblin/femaleGoblinUp.png");
    femaleOrcDownTexture.loadFromFile("assets/femaleGoblin/femaleGoblinDown.png");
    femaleOrcDeadTexture.loadFromFile("assets/femaleGoblin/femaleGoblinDead.png");

    maleOrcLeftTexture.loadFromFile("assets/maleGoblin/maleGoblinLeft.png");
    maleOrcRightTexture.loadFromFile("assets/maleGoblin/maleGoblinRight.png");
    maleOrcUpTexture.loadFromFile("assets/maleGoblin/maleGoblinUp.png");
    maleOrcDownTexture.loadFromFile("assets/maleGoblin/maleGoblinDown.png");
    maleOrcDeadTexture.loadFromFile("assets/maleGoblin/maleGoblinDead.png");
}

/**
 * @brief levels with different monster spawns
 */
void Play::loadMap(int mapNumber)
{
    player = std::make_unique<Player>(playerLeftTexture, playerRightTexture, playerUpTexture, playerDownTexture, playerDeadTexture, sf::Vector2f(500.f, 350.f));

    switch (mapNumber) {
        case 1:
            spawnMaleOrc(sf::Vector2f(300.f, 200.f));
            spawnFemaleOrc(sf::Vector2f(700.f, 500.f));
            break;
        case 2:
            spawnMaleOrc(sf::Vector2f(300.f, 200.f));
            spawnMaleOrc(sf::Vector2f(700.f, 200.f));
            spawnFemaleOrc(sf::Vector2f(500.f, 100.f), 250.f);
            spawnFemaleOrc(sf::Vector2f(200.f, 600.f));
            break;
        case 3:
            spawnMaleOrc(sf::Vector2f(200.f, 200.f));
            spawnMaleOrc(sf::Vector2f(800.f, 200.f));
            spawnMaleOrc(sf::Vector2f(500.f, 100.f));
            spawnFemaleOrc(sf::Vector2f(300.f, 600.f));
            spawnFemaleOrc(sf::Vector2f(300.f, 600.f));
            spawnFemaleOrc(sf::Vector2f(700.f, 600.f));
            break;
    }
}

/**
 * @brief spawns new orcs by appending them to the vector of enemies
 */
void Play::spawnMaleOrc(const sf::Vector2f position)
{
    orcEnemies.push_back(std::make_unique<MaleOrc>(
        maleOrcLeftTexture, maleOrcRightTexture, maleOrcUpTexture, maleOrcDownTexture, maleOrcDeadTexture, position));
}

void Play::spawnFemaleOrc(const sf::Vector2f position, float moveDistance)
{
    orcEnemies.push_back(std::make_unique<FemaleOrc>(
        femaleOrcLeftTexture, femaleOrcRightTexture, femaleOrcUpTexture, femaleOrcDownTexture, femaleOrcDeadTexture, position, moveDistance));
}

/**
 * @brief random spawner using std::random
 */
void Play::spawnRandomEnemy()
{
    std::uniform_int_distribution<int> edgeDist(0, 5);
    std::uniform_real_distribution<float> posDist(100.f, 900.f);

    sf::Vector2f spawnPos;
    int edge = edgeDist(rng);

    switch (edge) {
        case 0:
            spawnPos = sf::Vector2f(posDist(rng), 50.f);
            break;
        case 1:
            spawnPos = sf::Vector2f(900, posDist(rng));
            break;
        case 2:
            spawnPos = sf::Vector2f(posDist(rng), 700.f);
            break;
        case 3:
            spawnPos = sf::Vector2f(50.f, posDist(rng));
            break;
        case 4:
            spawnPos = sf::Vector2f(500.f, posDist(rng));
            break;
        case 5:
            spawnPos = sf::Vector2f(posDist(rng), 300.f);
            break;
    }

    if (rng() % 10 < 8) {
        spawnMaleOrc(spawnPos);
    } else { 
        spawnFemaleOrc(spawnPos);
    }
}

/**
 * @brief send the player class the events to later check for movement or attacks for example
 */
void Play::handleInput(const sf::Event& event)
{
    player->handleInput(event);
}

/**
 * @brief Handle all the updates basically
 * @details handles if it's time to spawn enemies, checks if player can move
 *
 */
void Play::update(float dt)
{

    if (player->isUnAlive()) {
        game->changeToGameOver(timer);      ///if dead change to gameover
        return;
    }

    timer += dt;            /// add the delta to the timers
    spawnTimer += dt;

    /**
     * @details between the minInterval and the spawnInterval that gets
     * shorter with time pick the highest interval
     * will always spawn with the minInt after a while.
     */
    float currentSpawnInt = std::max(minInterval, spawnInterval - timer / 10.f);
    if (spawnTimer >= currentSpawnInt) {
        spawnRandomEnemy();
        spawnTimer = 0.f;
    }
    
    sf::Vector2f oldPlayerPos = player->getPosition();
    std::vector<sf::Vector2f> oldEnemyPos;
    for (const auto& enemy : orcEnemies) {
        oldEnemyPos.push_back(enemy->getPosition());
    }

    player->update(dt);
    sf::Vector2f playerPos = player->getPosition();

    for (auto& enemy : orcEnemies) {
        if (!enemy->isUnAlive()) {
            enemy->setChasePoint(playerPos);
            enemy->update(dt);
        }
    }

    orcCollision(oldEnemyPos);
    playerCollision(oldPlayerPos);

    handleProjectiles();
    for (auto& p : projectiles) {
        p.update(dt);
    }

    projectileCollision();
    removeProjectiles();
    updateUI();
}

void Play::updateUI()
{
    int min = static_cast<int>(timer) / 60;
    int sec = static_cast<int>(timer) % 60;
    std::stringstream output;

    output << "Time: " << min << "m " << sec << "s";
    timerText.setString(output.str());

    if (player) {
        healthText.setString("Health: " + std::to_string(player->getHealth()) + " / " + std::to_string(player->getMaxHealth()));

        //ADD changing healthbar
    }
}


/**
 * @brief check if orcs collide with each other
 */
void Play::orcCollision(const std::vector<sf::Vector2f>& oldPosition)
{
    for (size_t i = 0; i < orcEnemies.size(); ++i) {
        if (orcEnemies[i]->isUnAlive()) continue;

        for (size_t j = i + 1; j < orcEnemies.size(); ++j) {
            if (orcEnemies[j]->isUnAlive()) continue;

            if (orcEnemies[i]->collisionControl(*orcEnemies[j])) {
                orcEnemies[i]->setPosition(oldPosition[i]);
                orcEnemies[j]->setPosition(oldPosition[j]);
            }
        }
    }
}

/**
 * @brief check if player collides with orcs and 
 * knock player back if that's the case
 */
void Play::playerCollision(const sf::Vector2f& oldPosition)
{

    for (auto& enemy : orcEnemies) {
        if (enemy->isUnAlive()) continue;

        if (player->collisionControl(*enemy) && !player->isInv()) {
            player->takeDmg(10);

            sf::Vector2f kBDirection = player->getPosition() - enemy->getPosition();
            player->knockback(kBDirection);
            break;
        }
    }
}

/**
 * @brief projectile logic
 */
void Play::handleProjectiles()
{
    if (player->initAttack() && !player->isUnAlive()) {
        sf::Vector2f playerPosition = player->getPosition();
        sf::Vector2f velocity(0.f, 0.f);
        float projectileSpeed = player->getProjectileSpeed();

        switch (player->getCurrentDirection()) {
            case Direction::Right:
                velocity = sf::Vector2f(projectileSpeed, 0.f);
                break;
            case Direction::Left:
                velocity = sf::Vector2f(-projectileSpeed, 0.f);
                break;
            case Direction::Up:
                velocity = sf::Vector2f(0.f, -projectileSpeed);
                break;
            case Direction::Down:
                velocity = sf::Vector2f(0.f, projectileSpeed);
                break;
        }

        projectiles.emplace_back(projectileTexture, playerPosition, velocity);
        player->stopAttack();
    }
}


/**
 * @brief check if projectile collides with enemy
 */
void Play::projectileCollision()
{
    std::vector<size_t> projectilesToRemove;  

    for (size_t i = 0; i < projectiles.size(); ++i) {
        bool enemyHit = false;

        for (auto& enemy : orcEnemies) {
            if (enemy->isUnAlive()) continue;

            if (projectiles[i].collisionControl(*enemy)) {
                enemy->unAlive();
                enemyHit = true;
                break;
            }
        }

        /**
         * @brief if projectiles hits enemy put
         * it on a list for later removal
         */
        if (enemyHit) {
            projectilesToRemove.push_back(i);
        }
    }

    /**
     * @brief remove projectiles here
     */
    for (auto it = projectilesToRemove.rbegin(); it != projectilesToRemove.rend(); ++it) {
        projectiles.erase(projectiles.begin() + *it);
    }
}


/**
 * @brief remove projectiles outside of the world 
 */
void Play::removeProjectiles()
{
    projectiles.erase(
            std::remove_if(projectiles.begin(), projectiles.end(),
                [this](Projectile& p) {
                    sf::Vector2f pos = p.getPosition();
                    return pos.x < worldBounds.left ||
                           pos.x > worldBounds.width ||
                           pos.y < worldBounds.top ||
                           pos.y > worldBounds.height;
                    }), projectiles.end());
}

/**
 * @brief render every change that has been made
 */
void Play::draw(sf::RenderWindow& window)
{
    window.draw(backgroundSprite);

    for (const auto& enemy : orcEnemies) {
        enemy->draw(window);
    }

    player->draw(window);

    for (auto& p : projectiles) {
        p.draw(window);
    }

    window.draw(timerText);
    window.draw(healthText);
    window.draw(healthBarBg);
    window.draw(healthBar);
}
