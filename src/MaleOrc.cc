#include "MaleOrc.h"
#include <cmath>

MaleOrc::MaleOrc(const sf::Texture& leftTex,
                 const sf::Texture& rightTex,
                 const sf::Texture& upTex,
                 const sf::Texture& downTex,
                 const sf::Texture& unAliveTex,
                 const sf::Vector2f& position)
    : Enemy(leftTex, rightTex, upTex, downTex, unAliveTex, position)
{
    speed = 150.f;
}

void MaleOrc::setChasePoint(const sf::Vector2f& position)
{
    targetPosition = position;
}

/**
 * @brief simple pathing to chase point chooses the longest of x or y
 */
void MaleOrc::update(float dt)
{
    if (isUnAlive()) return;

    sf::Vector2f currentPosition = getPosition();
    sf::Vector2f distance = targetPosition - currentPosition;

    if (std::abs(distance.x) > std::abs(distance.y)) {
        if (distance.x > 0) {
            moveDirection(Direction::Right, dt);
        } else {
            moveDirection(Direction::Left, dt);
        }
    } else {
        if (distance.y > 0) {
            moveDirection(Direction::Down, dt);
        } else {
            moveDirection(Direction::Up, dt);
        }
    }
}
