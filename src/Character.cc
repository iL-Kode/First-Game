#include "Character.h"

Character::Character( const sf::Texture& leftTex,
                      const sf::Texture& rightTex,
                      const sf::Texture& upTex,
                      const sf::Texture& downTex,
                      const sf::Texture& unAliveTex,
                      const sf::Vector2f& position )
    : Sprite(rightTex),
      leftTexture(&leftTex),
      rightTexture(&rightTex),
      upTexture(&upTex),
      downTexture(&downTex),
      unAliveTexture(&unAliveTex),
      worldBounds(0, 0, 1024, 768)
{
    /**
     * @brief sets the initial position and scales the sprites down
     */
    setPosition(position);
    sprite.setOrigin(rightTex.getSize().x / 2.f, rightTex.getSize().y / 2.f);
    sprite.setScale(0.2f, 0.2f);
}

/**
 * @brief changes the world boundries in case we change the window size
 */
void Character::setWorldBounds(const sf::FloatRect& bounds)
{
    worldBounds = bounds;
}

/**
 * @brief check if the character will step outside of the bounds of the map
 */
bool Character::withinBounds(const sf::Vector2f& position) const
{
    sf::FloatRect charBounds = sprite.getGlobalBounds();
    sf::Vector2f offset = position - sprite.getPosition();
    charBounds.left += offset.x;
    charBounds.top += offset.y;

    return !(charBounds.left < worldBounds.left ||
             charBounds.top < worldBounds.top ||
             charBounds.left + charBounds.width > worldBounds.width ||
             charBounds.top + charBounds.height > worldBounds.height);
}

void Character::moveDirection(Direction dir, float dt)
{
    if (dead) return;

    currentDirection = dir;

    sf::Vector2f movement(0.f, 0.f);
    switch (dir) {
        case Direction::Right:
            movement.x = speed * dt;
            break;
        case Direction::Left:
            movement.x = -speed * dt;
            break;
        case Direction::Up:
            movement.y = -speed * dt;
            break;
        case Direction::Down:
            movement.y = speed * dt;
            break;
    }

    /**
     * checks if the next movement is okay
     */
    sf::Vector2f newPosition = sprite.getPosition() + movement;
    if (withinBounds(newPosition)) {
        sprite.setPosition(newPosition);
    }
    updateTexture();
}

Direction Character::getCurrentDirection() const
{
    return currentDirection;
}

void Character::setDirection(Direction dir)
{
    if (currentDirection != dir) {
        currentDirection = dir;
        updateTexture();
    }
}

/**
 * @brief updates the textures so it's facing the same direction as the player
 */
void Character::updateTexture()
{
    if (dead) {
        sprite.setTexture(*unAliveTexture);
        return;
    }

    switch (currentDirection) {
        case Direction::Right:
            sprite.setTexture(*rightTexture);
            break;
        case Direction::Left:
            sprite.setTexture(*leftTexture);
            break;
        case Direction::Up:
            sprite.setTexture(*upTexture);
            break;
        case Direction::Down:
            sprite.setTexture(*downTexture);
            break;
    }
    sf::Vector2u size = sprite.getTexture()->getSize();
    sprite.setOrigin(size.x / 2.f, size.y /2.f);
}

bool Character::isUnAlive() const
{
    return dead;
}

void Character::unAlive()
{
    dead = true;
    sprite.setTexture(*unAliveTexture);     ///changes to death texture
}
