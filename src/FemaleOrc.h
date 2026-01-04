#ifndef FEMALE_ORC_H
#define FEMALE_ORC_H
#include "Enemy.h"


/**
 * @brief Patrol enemy that moves back and forth
 * @details slower enemy that just minds its own business
 */
class FemaleOrc : public Enemy 
{
public:

    /**
     * @param moveDistance patrol distance
     */
    FemaleOrc( const sf::Texture& leftTex,
               const sf::Texture& rightTex,
               const sf::Texture& uptTex,
               const sf::Texture& downTex,
               const sf::Texture& unAliveTex,
               const sf::Vector2f& position,
               float moveDistance = 300.f);

    void update(float dt) override;

private:
    sf::Vector2f startPosition;
    float moveDistance;
    bool moveRight {false};
    bool moveLeft  {true};
};

#endif
