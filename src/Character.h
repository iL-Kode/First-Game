#ifndef CHARACTER_H 
#define CHARACTER_H 

#include <SFML/Graphics.hpp>
#include "Sprite.h"


/**
 * @brief Direction to determine the direction of the characters for different use cases
 */
enum class Direction
{
    Left, Right, Up, Down
};

/**
 * @brief Class for all the characters in game
 * @details, takes care of basic features for all characters
 * like movement, direction, death, base movement speed
 */
class Character : public Sprite
{
public:
    /**
     * @brief Constructs with all the textures for the character and start position
     */
    Character( const sf::Texture& leftTex, 
               const sf::Texture& rightTex, 
               const sf::Texture& upTex, 
               const sf::Texture& downTex,
               const sf::Texture& unAliveTex, 
               const sf::Vector2f& startPosition );

    virtual ~Character() = default;
    virtual void update(float dt) override = 0;
    Direction getCurrentDirection() const;

    /**
     * @brief sets the world boundries for the characters
     */
    void setWorldBounds(const sf::FloatRect& bounds);
    /**
     * @return bool if character is alive or not, and unAlive to kill the character
     */
    bool isUnAlive() const;
    void unAlive();

protected:
    /**
     * @brief simple movement to control the characters
     */
    void moveDirection(Direction dir, float dt);
    /**
     * @brief change the texture depending on situation
     */
    void updateTexture();
    /**
     * @brief change direction the character is facing
     */
    void setDirection(Direction dir);
    /**
     * @brief check if the move is valid
     */
    bool withinBounds(const sf::Vector2f& position) const;
   
    const sf::Texture* leftTexture;
    const sf::Texture* rightTexture;
    const sf::Texture* upTexture;
    const sf::Texture* downTexture;
    const sf::Texture* unAliveTexture;

    Direction currentDirection {Direction::Right};  /// current direction and always start with right
    float speed {200.f};                            /// base speed
    bool dead {false};                              /// if the characters is dead

private:
    sf::FloatRect worldBounds;

};

#endif
