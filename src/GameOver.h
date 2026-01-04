#ifndef GAME_OVER_H
#define GAME_OVER_H

#include <SFML/Graphics.hpp>
#include "State.h"

/**
 *
 *@brief Defines the Game Over state screen when the player dies
 *
 */

class GameOver : public State {
public:
    /**
     * @brief Constructs the GameOver state 
     * @param survivalTime, display how long the player survived for
     */
    GameOver(Game* game, float survivalTime);
    
    void handleInput(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    
private:
    sf::Font font;
    sf::Text gameOverText;
    sf::Text timeText;          /// the time in text for displaying to the user
    sf::Text instructionText;   /// Instruction to return to the menu screen
    
    float survivalTime;
};

#endif
