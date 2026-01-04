#ifndef SPRITE_H
#define SPRITE_H
#include <SFML/Graphics.hpp>

/**
 * @brief Main sprite for all objects
 * @details has the base collision control for all objects
 * and their hitboxes and also their positions
 */
class Sprite
{
public:
    Sprite(const sf::Texture& texture);
    virtual ~Sprite() = default;

    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window) const;

    /**
     * @brief current position for the object
     */
    sf::Vector2f getPosition() const;
    /**
     * @brief change current location
     * @param sends a vector with x and y values
     */
    void setPosition(const sf::Vector2f& position);
    /**
     * @brief hitboxes for the sprites
     */
    sf::FloatRect getBounds() const;

    /**
     * @brief check if sprite is colliding with something else
     */
    bool collisionControl(const Sprite& other) const;

protected:
    /**
     * @brief the sfml base class for all objects
     */
    sf::Sprite sprite;

};

#endif
