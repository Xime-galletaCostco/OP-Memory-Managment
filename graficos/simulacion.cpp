#include <SFML/Graphics.hpp>
#include "simulacion.hpp"
#include "..\src\OPMMLib\roundRobin.hpp"
#include <queue>
#include <vector>
#include <cmath>//para el circulo de rr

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
    //seccion para round robin
    sf::RectangleShape circuloRR({540.f, 730.f});
    circuloRR.setPosition({330.f, 95.f});
    circuloRR.setFillColor(sf::Color(71, 72, 116));
    circuloRR.setOutlineThickness(3.f);             
    circuloRR.setOutlineColor(sf::Color::White);   
    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {}
    sf::Text tituloRR(font, "ROUND ROBIN", 26);
    tituloRR.setFillColor(sf::Color::White);
    sf::FloatRect bounds = tituloRR.getLocalBounds();
    tituloRR.setOrigin({bounds.position.x + bounds.size.x / 2.f,bounds.position.y + bounds.size.y / 2.f});
    tituloRR.setPosition({330.f + 540.f / 2.f, 95.f + 30.f});
    


    simulacionCallback callback = [&](
        int ciclo,
        const Paquete&,
        const std::list<Bloque>&,
        const std::queue<Proceso>& mainqueue,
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
        window.draw(circuloRR);
        window.draw(tituloRR);
        std::queue<Proceso>copiarr=mainqueue;
        std::vector<Proceso>recorrerRR;//aqui se copia a un vector para poder tener el total y asi calcular e iterar
        while(!copiarr.empty()){
            recorrerRR.push_back(copiarr.front());
            copiarr.pop();
        }
        sf::Vector2f centro(600.f,480.f);
        float radio=200.f;
        const float PI=3.14159256f;
        sf::Text textoBack(font,"BACK",18);
        sf::Text textoFront(font,"FRONT",18);
        textoBack.setFillColor(sf::Color::White);
        textoFront.setFillColor(sf::Color::White);
        textoBack.setPosition({centro.x-95.f,centro.y-radio-35.f});
        textoFront.setPosition({centro.x+25.f,centro.y-radio-35.f});
        window.draw(textoBack);
        window.draw(textoFront);
        //aqui ya vamos a empezar a dibujar el circulo
        if(!recorrerRR.empty()){
            float grados=360.f/static_cast<float>(recorrerRR.size());
            float anguloactual=-90.f;
            sf::VertexArray lineas(sf::PrimitiveType::Lines);//para que se pongan las lineas bien ya esta predeterminado
            for(auto i=0;i<recorrerRR.size();i++){
                //para que se vea lindo voy a poner que si es par se dibuje de un color distinto
                bool azul=(i%2==0);
                sf::Color colorRebanada=azul? sf::Color(55,110,200):sf::Color::White;
                sf::Color textoRebanada=azul? sf::Color::White:sf::Color(30,30,60);
                sf::VertexArray rebanada(sf::PrimitiveType::TriangleFan);
                rebanada.append({centro,colorRebanada});
                int pasos=30;
                for(int p =0;p<=pasos;p++){
                    float ang=anguloactual+(grados*p/pasos);
                    float rad=ang*PI/180.f;
                    rebanada.append({{centro.x + radio * std::cos(rad), centro.y + radio * std::sin(rad)},colorRebanada});
                }
                 window.draw(rebanada);
                 if(recorrerRR.size()>1){
                    float radInicio=anguloactual*PI/180.f;
                    lineas.append({centro, sf::Color(30, 30, 30)});
                    lineas.append({{centro.x + radio * std::cos(radInicio), centro.y + radio * std::sin(radInicio)},sf::Color(30, 30, 30)});
                }
                float radMedio = (anguloactual + grados / 2.f) * PI / 180.f;
                std::string etiqueta = "P" + std::to_string(recorrerRR[i].id) + "\n"
                                     + std::to_string(recorrerRR[i].tam) + " KB\n"
                                     + "C: " + std::to_string(recorrerRR[i].cuanto);

                sf::Text txt(font, etiqueta, 16);
                txt.setFillColor(textoRebanada);

                sf::FloatRect b = txt.getLocalBounds();
                txt.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
                txt.setPosition({
                    centro.x + (radio * 0.62f) * std::cos(radMedio),
                    centro.y + (radio * 0.62f) * std::sin(radMedio)
                });
                window.draw(txt);
                anguloactual += grados;
            }
            if (recorrerRR.size() > 1) {
                window.draw(lineas);
            }
        } else {
            sf::CircleShape circuloVacio(radio);
            circuloVacio.setOrigin({radio, radio});
            circuloVacio.setPosition(centro);
            circuloVacio.setFillColor(sf::Color(50, 50, 90));
            circuloVacio.setOutlineThickness(3.f);
            circuloVacio.setOutlineColor(sf::Color::White);
            window.draw(circuloVacio);
        }
                
        window.display();
        return true;
    };
    roundRobin(memoria, datos, callback);
    while (window.isOpen()) {
    while (const auto event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::S || key->code == sf::Keyboard::Key::Escape) {
                window.close();
            }
        }
    }
}
}