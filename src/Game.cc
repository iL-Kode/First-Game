#include "Game.h"
#include "Menu.h"
#include "Play.h"
#include "GameOver.h"


Game::Game() : window(sf::VideoMode(1024, 768), "Game")
{
    window.setVerticalSyncEnabled(true);
    //window.setFramerateLimit(120);
    currentState = std::make_unique<Menu>(this);
}

/**
 * @brief send this.game and continue with chosen state
 */
void Game::changeToMenu()
{
    currentState = std::make_unique<Menu>(this);
}

void Game::changeToPlay(int mapNumber)
{
    currentState = std::make_unique<Play>(this, mapNumber);
}

void Game::changeToGameOver(float survivalTime)
{
    currentState = std::make_unique<GameOver>(this, survivalTime);
}

void Game::run()
{
    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();
        processEvent();
        update(dt);
        draw();
    }
}

void Game::processEvent() 
{
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            window.close();

        if (currentState) {
            currentState->handleInput(event);
        }
    }
}

void Game::update(float dt)
{
    if (currentState) {
        currentState->update(dt);
    }
}

void Game::draw()
{

    window.clear(sf::Color::Black);
    
    if (currentState) {
        currentState->draw(window);
    }

    window.display();
}
