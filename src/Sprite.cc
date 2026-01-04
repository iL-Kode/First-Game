#include "Sprite.h"

Sprite::Sprite(const sf::Texture& texture)
{
    sprite.setTexture(texture);
}

void Sprite::draw(sf::RenderWindow& window) const
{
    window.draw(sprite);
}

sf::Vector2f Sprite::getPosition() const
{
    return sprite.getPosition();
}

void Sprite::setPosition(const sf::Vector2f& position)
{
    sprite.setPosition(position);
}

sf::FloatRect Sprite::getBounds() const
{
    auto bounds = sprite.getGlobalBounds();
    bounds.width *= 0.2f;
    bounds.height *= 0.2f;
    return bounds;
}

bool Sprite::collisionControl(const Sprite& other) const
{
    sf::FloatRect thisSprite {this->getBounds()};
    sf::FloatRect otherSprite {other.getBounds()};

    return thisSprite.intersects(otherSprite);
}
