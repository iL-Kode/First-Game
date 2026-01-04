#ifndef MALE_ORC_H
#define MALE_ORC_H
#include "Enemy.h"

/**
 * @brief Enemy that actively pursues the player
 * @details Move towards the player's location prioritizing 
 * the axis with the greatest distance. Lower speed than player.
 */
class MaleOrc : public Enemy
{
public:
    MaleOrc(const sf::Texture& leftTex, 
            const sf::Texture& rightTex, 
            const sf::Texture& upTex, 
            const sf::Texture& downTex,
            const sf::Texture& unAliveTex, 
            const sf::Vector2f& position);

    void update(float dt) override;

    /**
     * @brief implements the virtual method from inherited class
     */
    void setChasePoint(const sf::Vector2f& position) override;


private:
    sf::Vector2f targetPosition;

};
#endif
