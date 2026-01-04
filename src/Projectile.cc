#include "Projectile.h"

Projectile::Projectile(const sf::Texture& texture, 
                       const sf::Vector2f& initialPosition,
                       const sf::Vector2f& velocityVector) 
    : Sprite(texture),
      velocity(velocityVector)
{
    sprite.setOrigin(texture.getSize().x / 2.f, texture.getSize().y / 2.f);
    sprite.setPosition(initialPosition);
    sprite.setScale(0.10f, 0.10f);
}

void Projectile::update(float dt)
{
    sprite.move(velocity * dt);
}
