#include "Game.h"
#include <iostream>

Game::Game()
    : state(GameState::Menu),
      flagPause(false),
      player(20, 400),
      map(),
      hud(),
      fireballContainer(),
      coinContainer(map),
      menu(map.getScreenWidth(), map.getScreenHeight()),
      endGame(map.getScreenWidth(), map.getScreenHeight()),
      windowRef(nullptr)
{
    if (!music.openFromFile("../ressources/songs/ansisys.ogg"))
        std::cout << "Erreur lors du chargement de la musique" << std::endl;
    music.setVolume(10.f);
    music.setLoop(true);
    music.play();
}

void Game::run()
{
    sf::RenderWindow window(sf::VideoMode(map.getScreenWidth(), map.getScreenHeight(), map.getTileSize()), "Quest Plateformer");
    window.setFramerateLimit(60);
    windowRef = &window;

    sf::err().rdbuf(nullptr);

    while (window.isOpen())
    {
        processEvents(window);
        update();
        render(window);
    }
}

void Game::processEvents(sf::RenderWindow& window)
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        switch (event.type)
        {
            case sf::Event::Closed:
                window.close();
                break;
            case sf::Event::KeyReleased:
            {
                bool flagInGame = (state == GameState::Playing);
                menu.update(event, flagInGame, window, hud, flagPause);
                if(flagInGame != (state == GameState::Playing))
                    state = flagInGame ? GameState::Playing : GameState::Menu;
                break;
            }
            default:;
        }
    }
}

void Game::update()
{
    bool flagInGame = (state == GameState::Playing);
    bool flagEndGame = (state == GameState::EndGame);
    bool flagGameOver = (state == GameState::GameOver);

    if(flagInGame)
    {
        player.update(map, flagInGame, map.getTiles(), fireballContainer, coinContainer, flagEndGame, flagGameOver, flagPause);
        if(!flagInGame)
            state = flagEndGame ? GameState::EndGame : GameState::GameOver;
    }
    else if(flagEndGame || flagGameOver)
    {
        endGame.update(sf::Event(), flagInGame, *windowRef, flagEndGame);
        if(flagInGame)
            state = GameState::Playing;
    }
}

void Game::render(sf::RenderWindow& window)
{
    window.clear();

    bool flagInGame = (state == GameState::Playing);
    bool flagEndGame = (state == GameState::EndGame);
    bool flagGameOver = (state == GameState::GameOver);

    if(flagInGame)
    {
        window.draw(map);
        hud.draw(window, map, player);
        fireballContainer.draw(window);
        coinContainer.draw(window);
        player.draw(window);
    }
    else if(flagEndGame || flagGameOver)
    {
        endGame.draw(window, hud.getChrono());
    }
    else
    {
        menu.draw(window);
    }

    window.display();
}
