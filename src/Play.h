#ifndef PLAY_H 
#define PLAY_H 

#include "State.h"
#include "Player.h"
#include "Projectile.h"
#include "Enemy.h"
#include "MaleOrc.h"
#include "FemaleOrc.h"
#include <memory>
#include <vector>
#include <random>
#include "Map.h"

/**
 * @brief play state for the actual game
 * @details manages the player, enemiesm projectiles and game logic
 * applies the collision control, health tracking and implements pprogressive difficulty
 * by increasing spawn rates over time
 */
class Play : public State
{
public:
    /**
     * @param mapNumber maps to map 1-3 with varying difficulty settings
     */
    Play(Game* game, int mapNumber);

    /**
     * @brief Handles player input 
     * @param event SFML event to process
     */
    void handleInput(const sf::Event& event) override;
    /**
     * @brief updates all games entities and logic
     */
    void update(float dt) override;

    /**
     * @brief Renders all enemies, background, player, projectiles
     * @param window SFML window to draw to
     */
    void draw(sf::RenderWindow& window) override;

private:
    /**
     * @brief loads all the textures to be used by the characters and projectiles
     * reuses the same textures to save resources
     */
    void loadTextures();         
    void loadMap(int mapNumber);
    /**
     * @brief methods to spawn enemies and randomises their locations
     * @details random uses the other two functions and std::random to
     * create random spawn locations in random time intervalls
     */
    void spawnMaleOrc(const sf::Vector2f position);
    void spawnFemaleOrc(const sf::Vector2f position, float moveDistance = 200.f);
    void spawnRandomEnemy();
    /*@brief handles the projectile logic */
    void handleProjectiles();
    /**
     * @brief updates ui elements, timer, healthbar
     */
    void updateUI();

    //void checkCollisions();
    
    /**
     * @details new collision controlls for different collision cases
     * orc on orc, player on orc, projectile on orc
     */
    void orcCollision(const std::vector<sf::Vector2f>& oldPosition);
    void playerCollision(const sf::Vector2f& oldPosition);
    void projectileCollision();
    /**
     * @brief projectile cleanup after hit
     */
    void removeProjectiles();
    Map map;

    float timer {0.f};          ///total elapsed time
    float spawnTimer {0.f};     ///time since last enemy spawn
    float spawnInterval {5.f};  ///max spawn interval
    float minInterval {1.f};    ///min interval

    sf::Texture backgroundTexture;  ///background textures
    sf::Sprite backgroundSprite;    /// and the sprite version


    int currentMap;
    sf::FloatRect worldBounds {0, 0, 1024, 768};    ///the outher bounds of the map
    sf::Font font;
    sf::Text timerText;
    sf::Text healthText;

    sf::RectangleShape healthBarBg;         ///healthbar not really implemented yet
    sf::RectangleShape healthBar;

    std::random_device random;          ///randomness used for spawn of enemies
    std::mt19937 rng;


    /**
     * @brief all the reusable textures
     */
    sf::Texture projectileTexture;      

    sf::Texture playerLeftTexture;
    sf::Texture playerRightTexture;
    sf::Texture playerUpTexture;
    sf::Texture playerDownTexture;
    sf::Texture playerDeadTexture;

    sf::Texture femaleOrcLeftTexture;
    sf::Texture femaleOrcRightTexture;
    sf::Texture femaleOrcUpTexture;
    sf::Texture femaleOrcDownTexture;
    sf::Texture femaleOrcDeadTexture;

    sf::Texture maleOrcLeftTexture;
    sf::Texture maleOrcRightTexture;
    sf::Texture maleOrcUpTexture;
    sf::Texture maleOrcDownTexture;
    sf::Texture maleOrcDeadTexture;

    std::unique_ptr<Player> player;                 /// ptr to the player in play
    std::vector<Projectile> projectiles;            /// vector of all the projectiles in play
    std::vector<std::unique_ptr<Enemy>> orcEnemies; /// all the enmies in play

};

#endif
