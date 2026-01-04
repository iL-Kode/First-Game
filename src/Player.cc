#include "Player.h"
#include <cmath>

Player::Player(const sf::Texture& leftTex,
               const sf::Texture& rightTex,
               const sf::Texture& upTex,
               const sf::Texture& downTex,
               const sf::Texture& unAliveTex,
               const sf::Vector2f& position)
    : Character(leftTex, rightTex, upTex, downTex, unAliveTex, position)
{
    speed = 250.f;
}

/**
 * @brief handle all the player inputs
 */
void Player::handleInput(const sf::Event& event)
{
    if (dead) return;

    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::W) moveUp = true;
        if (event.key.code == sf::Keyboard::S) moveDown = true;
        if (event.key.code == sf::Keyboard::D) moveRight = true;
        if (event.key.code == sf::Keyboard::A) moveLeft = true;
        if (event.key.code == sf::Keyboard::Space) attack = true;
    } else if (event.type == sf::Event::KeyReleased) {
        if (event.key.code == sf::Keyboard::W) moveUp = false;
        if (event.key.code == sf::Keyboard::S) moveDown = false;
        if (event.key.code == sf::Keyboard::D) moveRight = false;
        if (event.key.code == sf::Keyboard::A) moveLeft = false;
    }
}

/**
 * @details checks all the timers for player
 * is attack possible yet?, still invincible?
 */ 
void Player::update(float dt) 
{
    if (dead) return;

    if (invTimer > 0.f) {
        invTimer -= dt;
    }

    if (attackCooldown > 0.f) {
        attackCooldown -= dt;
    }

    if (attack && attackCooldown <= 0.f) {
        attackCooldown = attackCooldownTime;
    } else {
        attack = false;
    }


    /**
     * @detail is there a knockback effect in play and if so
     * can the player move there
     */
    if (knockbackStrength.x != 0.f || knockbackStrength.y != 0.f) {
        sf::Vector2f newPos = sprite.getPosition() + knockbackStrength * dt;
        if (withinBounds(newPos)) {
            sprite.setPosition(newPos);
        }

        /**
         * @details checks if the knockback is stronger than the decay
         * if that's the case basically: abs(knockback) - decay
         * but don't affect the direction the player is moving
         */
        float decay = knockbackDecay * dt;
        if (std::abs(knockbackStrength.x) > decay) {
            knockbackStrength.x -= (knockbackStrength.x > 0 ? decay : -decay);
        } else {
            knockbackStrength.x = 0.f;
        }

        if (std::abs(knockbackStrength.y) > decay) {
            knockbackStrength.y -= (knockbackStrength.y > 0 ? decay : -decay);
        } else {
            knockbackStrength.y = 0.f;
        }
    }

    /**
     * @brief player movement
     */
    sf::Vector2f    dir(0.f, 0.f);
    if (moveUp)     dir.y -= 1.f;
    if (moveDown)   dir.y += 1.f;
    if (moveLeft)   dir.x -= 1.f;
    if (moveRight)  dir.x += 1.f;

    /**
     * fix diagonal movement so it's not faster
     */
    if (dir.x != 0.f || dir.y != 0.f) {
        float length = std::sqrt(dir.x * dir.x + dir.y * dir.y);
        dir /= length;

        /**
         * @brief turn the player
         */
        if (std::abs(dir.x) > std::abs(dir.y)) {
            if (dir.x > 0) setDirection(Direction::Right);
            else setDirection(Direction::Left);
        } else {
            if (dir.y > 0) setDirection(Direction::Down);
            else setDirection(Direction::Up);
        }

        sf::Vector2f movement = dir * speed * dt;                       ///move the player based on the time that has passed
        sf::Vector2f newPos = sprite.getPosition() + movement;
        
        if (withinBounds(newPos)) {
            sprite.setPosition(newPos);
        }
    }
}

void Player::takeDmg(int damage)
{
    if (invTimer > 0.f || dead) return;

    health -= damage;

    if (health <= 0) {
        health = 0;
        unAlive();
    } else {
        invTimer = invDuration;
    }
}

void Player::knockback(const  sf::Vector2f& direction)
{
    if (dead) return;

    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    if (length > 0.f) {
            float knockbackForce = 300.f;
            knockbackStrength = (direction / length) * knockbackForce;
    }
}

bool Player::initAttack() const
{
    return attack;
}

void Player::stopAttack()
{
    attack = false;
}

float Player::getProjectileSpeed() const
{
    return projectileSpeed;
}
