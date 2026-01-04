#include "GameOver.h"
#include "Game.h"
#include <sstream>
#include <iomanip>

GameOver::GameOver(Game* game, float time) : State(game), survivalTime(time)
{
    font.loadFromFile("assets/font/RobotoSlab.ttf");

    gameOverText.setFont(font);             
    gameOverText.setString("YOU DIED");
    gameOverText.setCharacterSize(80);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(350.f, 250.f);

    std::stringstream output;
    int min = static_cast<int>(survivalTime) / 60;
    int sec = static_cast<int>(survivalTime) % 60;
    output << "Survived: " << min << "m " << sec << "s";

    timeText.setFont(font);
    timeText.setString(output.str());
    timeText.setCharacterSize(40);
    timeText.setFillColor(sf::Color::White);
    timeText.setPosition(380.f, 370.f);

    instructionText.setFont(font);
    instructionText.setString("Press ENTER to return to menu");
    instructionText.setCharacterSize(25);
    instructionText.setFillColor(sf::Color(150, 150, 150));
    instructionText.setPosition(320.f, 500.f);
}

/**
 * @brief Event listener for specifically enter to restart the game to menu
 */
void GameOver::handleInput(const sf::Event& event) 
{
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Enter) {
            game->changeToMenu();
        }
    }
}

void GameOver::update(float) 
{

}

/**
 * draws the death screen and timer
 */
void GameOver::draw(sf::RenderWindow& window)
{
    window.draw(gameOverText);
    window.draw(timeText);
    window.draw(instructionText);
}
