#ifndef GAME_H 
#define GAME_H 

#include <SFML/Graphics.hpp>
#include "State.h"
#include <memory>

/**
 * @brief Main Game class for the game
 * @details Manages the game loop and the different states of the game
 */

class State;

class Game {
public:
    Game();
    void run();

    /**
     * @brief The three states of the program
     * @details Handles what the users sees and when depending och state of the game
     */
    void changeToMenu();
    void changeToPlay(int mapNumber);
    void changeToGameOver(float survivalTime);

private:
    /**
     * @brief Handles SFML events
     */
    void processEvent();
    /**
     * @brief Updates the logic
     */
    void update(float dt);
    /**
     * @brief Renders the changes
     */
    void draw();

    sf::RenderWindow window;
    sf::Clock clock;
    /**
     * @param points to the current state of the game
     */
    std::unique_ptr<State> currentState;
};


#endif
