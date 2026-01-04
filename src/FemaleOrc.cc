#include "FemaleOrc.h"

/**
 * @brief loads in textures and forwards them to sprite
 * @parameter moveDistance decides how far it patrols back and forth
 */
FemaleOrc::FemaleOrc(const sf::Texture& leftTex,
                     const sf::Texture& rightTex,
                     const sf::Texture& upTex,
                     const sf::Texture& downTex,
                     const sf::Texture& unAliveTex,
                     const sf::Vector2f& position,
                     float moveDist)
    : Enemy(leftTex, rightTex, upTex, downTex, unAliveTex, position),
    startPosition(position),
    moveDistance(moveDist)
{
    speed = 100.f;
}

/**
 * @brief unless dead patrol left and right
 */
void FemaleOrc::update(float dt)
{
    if(isUnAlive()) return;

    sf::Vector2f currentPosition = getPosition();

    if (moveLeft) {
        if (currentPosition.x <= startPosition.x - moveDistance) {
            moveLeft = false; moveRight = true;
        } else {
            moveDirection(Direction::Left, dt);
        }
    }

    if (moveRight) {
        if (currentPosition.x >= startPosition.x + moveDistance) {
            moveRight = false; moveLeft = true;
        } else {
            moveDirection(Direction::Right, dt);
        }
    }
}
