#ifndef ENEMY_H 
#define ENEMY_H 

#include <SFML/Graphics.hpp>
#include "Character.h"

/**
 * @brief Base class for all enemy characters in the game
 */
class Enemy : public Character 
{
public:
    /**
     * @brief constructs an enemy with directional textures
     * @param all the different textures referenced from Play-state
     * @param unAliveTex, texture for dead
     * @param position
     */
    Enemy(  const sf::Texture& leftTex, 
            const sf::Texture& rightTex, 
            const sf::Texture& upTex, 
            const sf::Texture& downTex,
            const sf::Texture& unAliveTex,
            const sf::Vector2f& position );

    /**
     * @brief virtual destructor for cleanup
     */
    virtual ~Enemy() = default;
    /**
     * @brief Updates enemy behaviour and movement
     * @param dt delta time since last frame
     */
    void update(float dt) override = 0;
    /**
     * @brief sets the chase point for chaser enemies
     */
    virtual void setChasePoint(const sf::Vector2f&) {};
};

#endif
