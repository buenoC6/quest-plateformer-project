#ifndef HUDLAYER_H
#define HUDLAYER_H

#include <string>
#include "map.h"
#include "player.h"
#include <SFML/Graphics.hpp>

class HudLayer
{
public:
    HudLayer();
    virtual ~HudLayer();

    void draw(sf::RenderWindow& window, Map& map, Player& player);
    void restartChrono();

    sf::Text getChrono() const { return timeDisplayed; }
    sf::Text getFPS() const { return fpsDisplayed; }

private:
    void updateFPS();

    sf::Font font;
    sf::Text lifeDisplayed;
    sf::Text timeDisplayed;
    sf::Text fpsDisplayed;

    std::string fullStringLife;
    std::string fullStringTime;

    sf::Clock clock;
    sf::Clock fpsClock;
    int frameCount;
    float currentFPS;
};

#endif
