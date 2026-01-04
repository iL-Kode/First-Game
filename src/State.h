#ifndef STATE_H
#define STATE_H

#include <SFML/Graphics.hpp>
#include <memory>

/**
 * @brief pure virtual base class for the game states
 */
class Game;

class State
{
public:
    State(Game* game) : game(game) {};
    virtual ~State() = default;
    virtual void handleInput(const sf::Event& event) = 0;
    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window) = 0;

protected:
    Game* game;
};

#endif
