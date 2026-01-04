#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>
#include "Character.h"

/**
 * @brief The playable character class
 * @details handles everything involving this class, health, attack inputs
 * how fast the player attacks, taking damage, getting knocked back
 */
class Player : public Character 
{
public:
    /**
     * @brief constructor builds up like the other characters
     */
    Player( const sf::Texture& leftTex, 
            const sf::Texture& rightTex, 
            const sf::Texture& upTex, 
            const sf::Texture& downTex,
            const sf::Texture& unAliveTex,
            const sf::Vector2f& position );

    void handleInput(const sf::Event& event);
    void update(float dt) override;

    /**
     * @brief initializes attacks and stops them
     */
    bool initAttack() const;
    void stopAttack();
    /**
     * @note gets the projectile speed, in case i wanted power ups in the future
     */
    float getProjectileSpeed() const;

    /**
     * @details all the functions involving health and taking damage
     * @return isInv returns if the player has just taken damage and is 
     * invincible for a time
     * @brief knockback sends the player back the opposite direction if
     * he collides with an enemy
     */
    void takeDmg(int damage);
    int getHealth() const {return health;}
    int getMaxHealth() const {return maxHealth;}
    bool isInv() const {return invTimer > 0.f;}
    void knockback(const sf::Vector2f& direction);

private:
    float projectileSpeed {300.f};  /// speed of outgoing projectile, player has no clue what a projectile is though
    float attackCooldown {0.f};     /// timer since last attack
    float attackCooldownTime {1.f}; /// cooldown time between attacks

    bool moveUp {false};            /// movevement controls for player
    bool moveDown {false};
    bool moveRight {false};
    bool moveLeft {false};
    bool attack {false};

    int health {100};               /// current health
    int maxHealth {100};            /// maximal health
    float invTimer {0.f};           /// invincible timer
    float invDuration {1.0f};       /// for how long the player can't get hurt

    sf::Vector2f knockbackStrength {0.f, 0.f};      /// to calculate how far the player goes
    float knockbackDecay {300.f};                   /// retardation of the knockback
};

#endif
