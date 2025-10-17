#ifndef PLAYER_H
#define PLAYER_H

#include "map.h"
#include "fireballContainer.h"
#include "coinContainer.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>

class Player
{
public:
    Player();
    Player(int x, int y);
    virtual ~Player();
    Player(const Player& player) = default;
    Player& operator=(const Player& player) = default;

    void draw(sf::RenderWindow& window) const;
    void update(Map& map, bool& flagInGame, const int* level,
                FireballContainer& fireballContainer, CoinContainer& coinContainer,
                bool& flagEndGame, bool& flagGameOver, bool& flagPause);

    void deplacement(bool& flagInGame, Map& map, const int* level, bool& flagPause);
    void setLife(int newLife);
    int getLife() const;
    void setPlayerAtStart(Map& map);
    void updateAnimation();
    void isDead(Map& map, bool& flagEndGame, bool& flagInGame);

private:
    int positionX;
    int positionY;
    int life = 3;

    bool canJump = false;
    bool hasJump = false;
    bool isTopOfJump = true;

    float velocityY = 10.f;
    int fromHeight = 0;

    bool lockUp = false;
    bool lockDown = false;
    bool lockLeft = false;
    bool lockRight = false;

    int counterWalking = 0;
    int animationTimer = 0;

    const int WALL_TILE = 90;
    const int TILE_KILL = 188;
    const int EXIT_TILE = 186;

    // Variables pour l'animation de mort
    bool isDying = false;
    sf::Clock deathClock;
    float deathOffsetY = 0.f; // décalage vertical
    bool deathShakeRight = true; // tremblement horizontal

    // Spritesheet
    sf::Texture texture;
    sf::Sprite sprite;

    // Sons
    sf::Music soundDeath;
    sf::Music soundCoin;

    // Constantes
    const int MOVE_SPEED = 3;
    const int MAX_HEIGHT_JUMP = 80;
    const int PLAYER_HEIGHT = 50;
    const int PLAYER_WIDTH = 40;

    enum class PlayerState { Idle, Walking, Jumping, Falling, Dead };
    PlayerState state = PlayerState::Idle;

    int animationFrame = 0;
    sf::Clock animationClock;
    bool directionRight = true;
};

#endif // PLAYER_H
