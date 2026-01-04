#ifndef MENU_H
#define MENU_H

#include "State.h"
#include <SFML/Graphics.hpp>

/**
 *
 *@brief Defines the Menu state for the main menu screen
 *
 * @details Displays the game title and provides interactive buttons for
 * starting the game and choosing the map difficulty
 */

class Menu : public State
{
public:
    /**
     * @param game Pointer to main Game object for state transitions
     */
    Menu(Game* game);
    void handleInput(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;

private:
    sf::Font font;                  /// Font for text elements on screen
    sf::Text title;                 /// Title text
    sf::Text play;                  /// Play button text
    sf::Text map;                   /// Map selection button text
    sf::RectangleShape playButton;  /// Play button
    sf::RectangleShape mapButton;   /// Map button
    int currentMap {1};             /// Initial map value
};

#endif
