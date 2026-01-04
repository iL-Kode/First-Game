#include "Menu.h"
#include "Game.h"

Menu::Menu(Game* game) : State(game)
{
    font.loadFromFile("assets/font/RobotoSlab.ttf");

    title.setFont(font);
    title.setString("Orc Survivor");
    title.setCharacterSize(50);
    title.setPosition(350.f, 100.f);

    play.setFont(font);
    play.setString("Play");
    play.setCharacterSize(40);
    play.setPosition(470.f, 200.f);
    playButton.setSize(sf::Vector2f(200.f, 60.f));
    playButton.setPosition(450.f, 190.f);
    playButton.setFillColor(sf::Color::Red);

    map.setFont(font);
    map.setString("Map: 1");
    map.setCharacterSize(40);
    map.setPosition(470.f, 300.f);
    mapButton.setSize(sf::Vector2f(200.f, 60.f));
    mapButton.setPosition(450.f, 290.f);
    mapButton.setFillColor(sf::Color::Red);
}

/**
 * @brief handles mouse clicks on the buttons by giving the hitboxes
 */
void Menu::handleInput(const sf::Event& event) 
{
    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left){

            sf::Vector2f mousePoint(event.mouseButton.x, event.mouseButton.y);
            if (playButton.getGlobalBounds().contains(mousePoint)) {
                game->changeToPlay(currentMap);
            }

            if (mapButton.getGlobalBounds().contains(mousePoint)) {
                currentMap = (currentMap % 3) + 1;
                map.setString("Map: " + std::to_string(currentMap));
            }
        }
    }
}

void Menu::update(float)
{
}


/**
 * @brief loads in the buttons and text
 */
void Menu::draw(sf::RenderWindow& window)
{
    window.draw(title);
    window.draw(playButton);
    window.draw(play);
    window.draw(mapButton);
    window.draw(map);
}
