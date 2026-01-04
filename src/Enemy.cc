#include "Enemy.h"

Enemy::Enemy(const sf::Texture& leftTex, 
             const sf::Texture& rightTex, 
             const sf::Texture& upTex, 
             const sf::Texture& downTex,
             const sf::Texture& unAliveTex,
             const sf::Vector2f& position)
    : Character(leftTex, rightTex, upTex, downTex, unAliveTex, position)
{
    speed = 150.f;      ///base speed for enemies is slower for players
}
