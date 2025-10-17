#include "hud.h"

HudLayer::HudLayer()
{
    if(!font.loadFromFile("../ressources/police/arial.ttf"))
        std::cout << "Erreur chargement font HUD" << std::endl;

    // Texte pour la vie et le niveau
    lifeDisplayed.setFont(font);
    lifeDisplayed.setFillColor(sf::Color::White);
    lifeDisplayed.setPosition(20.f, 10.f);
    lifeDisplayed.setCharacterSize(25);

    // Texte pour le chrono
    timeDisplayed.setFont(font);
    timeDisplayed.setFillColor(sf::Color::White);
    timeDisplayed.setPosition(650.f, 10.f);
    timeDisplayed.setCharacterSize(25);

    // Texte pour les FPS
    fpsDisplayed.setFont(font);
    fpsDisplayed.setFillColor(sf::Color::Yellow);
    fpsDisplayed.setPosition(20.f, 40.f);
    fpsDisplayed.setCharacterSize(20);

    // Initialisation des compteurs FPS
    frameCount = 0;
    currentFPS = 0.f;

}

HudLayer::~HudLayer(){}//Destructeur

void HudLayer::restartChrono()
{
    clock.restart();
}

// Mise à jour des FPS
void HudLayer::updateFPS()
{
    frameCount++;
    if (fpsClock.getElapsedTime().asSeconds() >= 1.0f) {
        currentFPS = frameCount / fpsClock.getElapsedTime().asSeconds();
        frameCount = 0;
        fpsClock.restart();
    }
    fpsDisplayed.setString("FPS: " + std::to_string((int)currentFPS));
}

void HudLayer::draw(sf::RenderWindow& window, Map& map, Player& player)
{
    // Mettre à jour les textes
    lifeDisplayed.setString("Life: " + std::to_string(player.getLife()) +
                            "  Level: " + std::to_string(map.getLevel()));

    timeDisplayed.setString("Timer: " + std::to_string((int)clock.getElapsedTime().asSeconds()) + "s");

    updateFPS();

    // Dessiner tous les textes
    window.draw(lifeDisplayed);
    window.draw(timeDisplayed);
    window.draw(fpsDisplayed);
}
