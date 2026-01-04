#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <SFML/Graphics.hpp>
#include "Sprite.h"

/**
 * @brief the projectiles class used as an attack for the player
 */
class Projectile : public Sprite
{

/**
 * @brief constructor that chooses the initial position and speed of the projectile
 */
public:
    Projectile(const sf::Texture& texture, 
               const sf::Vector2f& initialPosition, 
               const sf::Vector2f& velocityVector);

    void update(float dt) override;

private:
    sf::Vector2f velocity;      ///speed of the projectile
};

#endif
