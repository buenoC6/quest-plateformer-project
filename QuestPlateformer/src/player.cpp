#include "player.h"
#include "Collision.h"
#include <SFML/System.hpp>

// ======================
// Constructeurs
// ======================
Player::Player() : positionX(0), positionY(0) {}

Player::Player(int x, int y) : positionX(x), positionY(y)
{
    // Chargement de la texture
    if (!texture.loadFromFile("../ressources/graphics/deadpool.png"))
        std::cerr << "Erreur durant le chargement du spritesheet du player." << std::endl;
    else
        sprite.setTexture(texture);

    sprite.setTextureRect(sf::IntRect(PLAYER_HEIGHT, PLAYER_WIDTH * 2.4, PLAYER_WIDTH, PLAYER_HEIGHT));

    // Sons
    if (!soundDeath.openFromFile("../ressources/songs/deathSound.ogg"))
        std::cerr << "Erreur lors du chargement du son de mort" << std::endl;
    soundDeath.setVolume(10.f);

    if (!soundCoin.openFromFile("../ressources/songs/coin.ogg"))
        std::cerr << "Erreur lors du chargement du son de pièce" << std::endl;
    soundCoin.setVolume(10.f);
}

Player::~Player() {}

// ======================
// Getters / Setters
// ======================
void Player::setLife(int newLife) { life = newLife; }
int Player::getLife() const { return life; }

void Player::setPlayerAtStart(Map& map)
{
    positionX = map.getStartX();
    positionY = map.getStartY();
}

// ======================
// Mort du joueur
// ======================
void Player::isDead(Map& map, bool& flagEndGame, bool& flagInGame)
{
    soundDeath.stop();
    soundDeath.play();

    isDying = true;
    deathClock.restart();
    life--;

    // initialiser la frame de départ
    sprite.setTextureRect(sf::IntRect(0, PLAYER_WIDTH * 3.6, PLAYER_WIDTH, PLAYER_HEIGHT));

    deathOffsetY = 0.f;
    deathShakeRight = true;
}

void Player::draw(sf::RenderWindow& window) const
{
    window.draw(sprite);
}

void Player::update(Map& map, bool& flagInGame, const int* level,
                    FireballContainer& fireballContainer, CoinContainer& coinContainer,
                    bool& flagEndGame, bool& flagGameOver, bool& flagPause)
{
    if (isDying)
    {
        sf::Time elapsed = deathClock.getElapsedTime();

        int deathFrame = static_cast<int>(elapsed.asMilliseconds() / 250);
        if (deathFrame > 2) deathFrame = 2;
        sprite.setTextureRect(sf::IntRect(deathFrame * PLAYER_HEIGHT, PLAYER_WIDTH * 3.6, PLAYER_WIDTH, PLAYER_HEIGHT));

        if ((elapsed.asMilliseconds() / 50) % 2 == 0)
        {
            deathShakeRight = !deathShakeRight;
        }
        float shakeOffsetX = deathShakeRight ? 2.f : -2.f;

        if (elapsed.asMilliseconds() < 500)
            deathOffsetY += 0.5f;

        sprite.setPosition(static_cast<float>(positionX) + shakeOffsetX,
                           static_cast<float>(positionY) + deathOffsetY);

        if (elapsed.asMilliseconds() >= 750)
        {
            isDying = false;
            sprite.setColor(sf::Color::White);
            deathOffsetY = 0.f;

            if (life <= 0)
            {
                flagEndGame = true;
                flagInGame = false;
                map.resetGame();
                life = 3;
            }

            setPlayerAtStart(map);
            sprite.setTextureRect(sf::IntRect(PLAYER_HEIGHT, PLAYER_WIDTH * 2.4, PLAYER_WIDTH, PLAYER_HEIGHT));


            fireballContainer.resetAll();
            coinContainer.loadConfig(map);
            coinContainer.resetAll();
            coinContainer.setLooted(false);

            hasJump = false;

            return;
        }

        return;
    }

    deplacement(flagInGame, map, level, flagPause);
    sprite.setPosition(static_cast<float>(positionX), static_cast<float>(positionY));

    if (sprite.getGlobalBounds().intersects(map.getVertices().getBounds()))
    {
        int tile = level[map.getTileNumber(positionX, positionY, PLAYER_WIDTH, PLAYER_HEIGHT)];

        if (tile == EXIT_TILE && coinContainer.isAllLooted())
        {
            map.changeToNextLevel(flagEndGame, flagInGame);
            setPlayerAtStart(map);
            fireballContainer.resetAll();
            coinContainer.loadConfig(map);
            coinContainer.resetAll();
            coinContainer.setLooted(false);

            if (flagEndGame)
                life = 3;
        }

        if (tile == TILE_KILL)
        {
            isDead(map, flagEndGame, flagInGame);
            return;
        }
    }

    for (int i = 0; i < fireballContainer.getNbFireball(); i++)
    {
        if (Collision::PixelPerfectTest(sprite, fireballContainer.getOneFireball(i).getSprite()))
        {
            isDead(map, flagEndGame, flagInGame);
            return;
        }
    }

    for (int i = 0; i < coinContainer.getNbCoin(); i++)
    {
        if (Collision::PixelPerfectTest(sprite, coinContainer.getOneCoin(i)) &&
            coinContainer.getThisCoin(i).getDisplay())
        {
            soundCoin.stop();
            soundCoin.play();
            coinContainer.changeToNextCoin();
        }
    }
}

void Player::deplacement(bool& flagInGame, Map& map, const int* level, bool& flagPause)
{
    if (isDying)
    {
        return;
    }

    bool moving = false;

    if (hasJump && !lockUp)
    {
        positionY -= velocityY * 0.7f;
        if (fromHeight - positionY >= MAX_HEIGHT_JUMP)
            isTopOfJump = true;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) && !lockLeft)
    {
        positionX -= MOVE_SPEED;
        moving = true;
        directionRight = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) && !lockRight)
    {
        positionX += MOVE_SPEED;
        moving = true;
        directionRight = true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && canJump && !lockUp)
    {
        hasJump = true;
        fromHeight = positionY;
        canJump = false;
        isTopOfJump = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
    {
        flagInGame = false;
        flagPause = true;
    }

    if (sprite.getGlobalBounds().intersects(map.getVertices().getBounds()))
    {
        lockRight = level[map.getTileNumber(positionX + 20, positionY, PLAYER_WIDTH, PLAYER_HEIGHT)] == WALL_TILE || positionX >= 780;
        lockLeft  = level[map.getTileNumber(positionX - 20, positionY, PLAYER_WIDTH, PLAYER_HEIGHT)] == WALL_TILE || positionX <= -5;

        if (level[map.getTileNumber(positionX, positionY + 25, PLAYER_WIDTH, PLAYER_HEIGHT)] == WALL_TILE)
        {
            canJump = true;
            isTopOfJump = false;
        }
        else if (isTopOfJump || !hasJump)
        {
            positionY += velocityY * 0.5f;
            hasJump = false;
        }

        lockUp = level[map.getTileNumber(positionX, positionY - 25, PLAYER_WIDTH, PLAYER_HEIGHT)] == WALL_TILE || positionY >= 455;
        if (lockUp) isTopOfJump = true;
    }

    if (hasJump && !isTopOfJump)
        state = PlayerState::Jumping;
    else if (!hasJump && positionY < fromHeight)
        state = PlayerState::Falling;
    else if (moving)
        state = PlayerState::Walking;
    else
        state = PlayerState::Idle;

    updateAnimation();
}


void Player::updateAnimation()
{
    float frameTime = 0.15f; // 150ms par frame

    if (animationClock.getElapsedTime().asSeconds() >= frameTime)
    {
        animationClock.restart();
        animationFrame = (animationFrame + 1) % 3; // 3 frames max
    }

    switch(state)
    {
        case PlayerState::Idle:
            sprite.setTextureRect(sf::IntRect(0, PLAYER_WIDTH * 2.4, PLAYER_WIDTH, PLAYER_HEIGHT));
            break;

        case PlayerState::Walking:
            sprite.setTextureRect(sf::IntRect(animationFrame * PLAYER_HEIGHT,
                                              directionRight ? PLAYER_WIDTH * 2.4 : PLAYER_WIDTH * 1.2,
                                              PLAYER_WIDTH, PLAYER_HEIGHT));
            break;

        case PlayerState::Jumping:
            sprite.setTextureRect(sf::IntRect(0, PLAYER_WIDTH * 4.8, PLAYER_WIDTH, PLAYER_HEIGHT));
            break;

        case PlayerState::Falling:
            sprite.setTextureRect(sf::IntRect(PLAYER_HEIGHT, PLAYER_WIDTH * 4.8, PLAYER_WIDTH, PLAYER_HEIGHT));
            break;

        case PlayerState::Dead:
            // géré séparément par update() pour animation de mort
            break;
    }
}

