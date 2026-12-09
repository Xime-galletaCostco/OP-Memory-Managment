#include <SFML/Graphics.hpp>
#include "simulacion.hpp"
#include "..\src\OPMMLib\roundRobin.hpp"

void ejecutarSimulacionGrafica(std::list<Bloque>& memoria, Paquete datos) {
   //pegamos lo de menu principal para mantener medidas
    const float LOGICAL_W = 900.f;
    const float LOGICAL_H = 1150.f;
    sf::Vector2u desktop = sf::VideoMode::getDesktopMode().size;
    float aspect = LOGICAL_W / LOGICAL_H;
    unsigned int winH = static_cast<unsigned int>(desktop.y * 0.88f);
    unsigned int winW = static_cast<unsigned int>(winH * aspect);
    if (winW > static_cast<unsigned int>(desktop.x * 0.90f)) {
        winW = static_cast<unsigned int>(desktop.x * 0.90f);
        winH = static_cast<unsigned int>(winW / aspect);
    }
    sf::RenderWindow window(
        sf::VideoMode({winW, winH}),
        "Simulacion - Round Robin y Memoria",
        sf::Style::Titlebar | sf::Style::Close
    );
    sf::View view(sf::FloatRect({0.f, 0.f}, {LOGICAL_W, LOGICAL_H}));
    window.setView(view);

    simulacionCallback callback = [&](
        int ciclo,
        const Paquete&,
        const std::list<Bloque>&,
        const std::queue<Proceso>&,
        const Proceso&,
        const std::string&
    ) -> bool {
        //AQUI VAMOS A DIBUJAR TODO USENLO A PARTIR DE AQUI
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                return false;
            }
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::S) {
                    window.close();
                    return false;
                }
            }
        }

        if (!window.isOpen()) return false;

        window.clear(sf::Color(30, 30, 30));
        window.display();
        return true;
    };
    roundRobin(memoria, datos, callback);
}