#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "player.h"
#include "map.h"
#include "hud.h"
#include "menu.h"
#include "fireballContainer.h"
#include "coinContainer.h"
#include "endGame.h"

enum class GameState {
    Menu,
    Playing,
    EndGame,
    GameOver
};

class Game {
public:
    Game();
    void run();

private:
    void processEvents(sf::RenderWindow& window);
    void update();
    void render(sf::RenderWindow& window);

    GameState state;
    bool flagPause;

    Player player;
    Map map;
    HudLayer hud;
    FireballContainer fireballContainer;
    CoinContainer coinContainer;
    Menu menu;
    EndGame endGame;

    sf::Music music;
    sf::RenderWindow* windowRef; // utile pour certaines fonctions qui ont besoin de la fenêtre
};
