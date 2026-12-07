#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "..\src\OPMMLib\menuPrincipal.hpp"

struct Opcion {
    std::string texto;
    int valor;
    sf::RectangleShape caja = sf::RectangleShape();
};

struct Grupo {
    std::string titulo;
    std::vector<Opcion> opciones;
    int seleccionada;
    int* destino;
};

struct CampoTexto {
    std::string titulo;
    std::string valor;
    sf::RectangleShape caja = sf::RectangleShape();
    int* destino;
};

Paquete menuPrincipal() {
    Paquete datos = {1024, 2, 750, 1, 256, 10};
    sf::RenderWindow window(sf::VideoMode(520, 680), "Configuracion", sf::Style::Titlebar | sf::Style::Close);
    sf::Font font;
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) return {0, 0, 0, 0, 0, 0};

    std::vector<Grupo> grupos = {
        {"Tamano de memoria:", {{"1024 KB", 1024}, {"4096 KB", 4096}, {"8192 KB", 8192}}, 0, &datos.memSize},
        {"Metodo de colocacion:", {{"Primer Ajuste", 1}, {"Peor Ajuste", 2}}, 0, &datos.allocatorFlag},
        {"Velocidad de ejecucion:", {{"Lenta", 1500}, {"Normal", 750}, {"Rapida", 100}}, 1, &datos.velocidad_ms}
    };

    std::vector<CampoTexto> campos = {
        {"Quantum del sistema:", "", sf::RectangleShape(), &datos.sysQuantum},
        {"Cuanto maximo de procesos:", "", sf::RectangleShape(), &datos.procQuantum},
        {"Tamano max. de proceso (min 1 KB):", "", sf::RectangleShape(), &datos.maxSize}
    };

    float y = 25.f;
    for (auto& g : grupos) {
        float w = (460.f - (g.opciones.size() - 1) * 12.f) / g.opciones.size();
        float x = 30.f;
        for (auto& op : g.opciones) {
            op.caja.setSize({w, 38.f});
            op.caja.setPosition({x, y + 28.f});
            op.caja.setOutlineThickness(2.f);
            op.caja.setOutlineColor(sf::Color::White);
            x += w + 12.f;
        }
        y += 92.f;
    }

    for (auto& c : campos) {
        c.caja.setSize({460.f, 38.f});
        c.caja.setPosition({30.f, y + 28.f});
        c.caja.setFillColor(sf::Color(71,72,116));
        c.caja.setOutlineThickness(2.f);
        y += 92.f;
    }

    sf::RectangleShape btnCerrar({110.f, 42.f}), btnGuardar({110.f, 42.f});
    btnCerrar.setPosition({260.f, 610.f});
    btnCerrar.setFillColor(sf::Color(175, 47, 55));
    btnGuardar.setPosition({380.f, 610.f});
    btnGuardar.setFillColor(sf::Color(53, 166, 0));

    int campoActivo = -1;

    auto dibujarTexto = [&](const std::string& str, sf::Vector2f centro, unsigned int tam, sf::Color col) {
        sf::Text t(str, font, tam);
        t.setFillColor(col);
        auto b = t.getLocalBounds();
        t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
        t.setPosition(centro);
        window.draw(t);
    };

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                datos.memSize = 0;
                window.close();
            }
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f pos = window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
                campoActivo = -1;
                for (auto& g : grupos) {
                    for (size_t i = 0; i < g.opciones.size(); i++) {
                        if (g.opciones[i].caja.getGlobalBounds().contains(pos)) {
                            g.seleccionada = i;
                            *g.destino = g.opciones[i].valor;
                        }
                    }
                }
                for (size_t i = 0; i < campos.size(); i++) {
                    if (campos[i].caja.getGlobalBounds().contains(pos)) campoActivo = i;
                }
                if (btnCerrar.getGlobalBounds().contains(pos)) {
                    datos.memSize = 0;
                    window.close();
                }
                if (btnGuardar.getGlobalBounds().contains(pos)) {
                    bool valido = true;
                    for (auto& c : campos) {
                        if (c.valor.empty() || std::stoi(c.valor) < 1) valido = false;
                    }
                    if (valido) {
                        for (auto& c : campos) *c.destino = std::stoi(c.valor);
                        window.close();
                    }
                }
            }
            if (event.type == sf::Event::TextEntered && campoActivo != -1) {
                if (event.text.unicode == 8 && !campos[campoActivo].valor.empty()) {
                    campos[campoActivo].valor.pop_back();
                } else if (event.text.unicode >= '0' && event.text.unicode <= '9' && campos[campoActivo].valor.size() < 6) {
                    campos[campoActivo].valor += static_cast<char>(event.text.unicode);
                }
            }
        }

        window.clear(sf::Color(30, 30, 30));
        float ty = 25.f;
        for (auto& g : grupos) {
            sf::Text titulo(g.titulo, font, 18);
            titulo.setFillColor(sf::Color::White);
            titulo.setPosition(30.f, ty);
            window.draw(titulo);
            for (size_t i = 0; i < g.opciones.size(); i++) {
                bool sel = (static_cast<int>(i) == g.seleccionada);
                g.opciones[i].caja.setFillColor(sel ? sf::Color::White : sf::Color(71,72,116));
                window.draw(g.opciones[i].caja);
                auto p = g.opciones[i].caja.getPosition();
                auto s = g.opciones[i].caja.getSize();
                dibujarTexto(g.opciones[i].texto, {p.x + s.x / 2.f, p.y + s.y / 2.f}, 15, sel ? sf::Color::Black : sf::Color::White);
            }
            ty += 92.f;
        }

        for (size_t i = 0; i < campos.size(); i++) {
            sf::Text titulo(campos[i].titulo, font, 18);
            titulo.setFillColor(sf::Color::White);
            titulo.setPosition(30.f, ty);
            window.draw(titulo);
            bool activo = (static_cast<int>(i) == campoActivo);
            bool invalido = campos[i].valor.empty() || std::stoi(campos[i].valor) < 1;
            campos[i].caja.setOutlineColor(invalido ? sf::Color(200, 40, 40) : (activo ? sf::Color(50, 120, 210) : sf::Color(70, 70, 70)));
            window.draw(campos[i].caja);
            sf::Text val(campos[i].valor + (activo ? "|" : ""), font, 16);
            val.setFillColor(sf::Color::White);
            val.setPosition(40.f, ty + 37.f);
            window.draw(val);
            ty += 92.f;
        }

        window.draw(btnCerrar);
        window.draw(btnGuardar);
        dibujarTexto("Cerrar", {315.f, 631.f}, 16, sf::Color::White);
        dibujarTexto("Guardar", {435.f, 631.f}, 16, sf::Color::White);
        window.display();
    }
    return datos;
}
