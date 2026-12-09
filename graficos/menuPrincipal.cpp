#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <algorithm>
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
    const float LOGICAL_W = 900.f;
    const float LOGICAL_H = 1150.f;

    //aqui por cuestiones de portabilidad tenemos que sacar el tam de cada monitor ya que nos variaba por alguna extra;a razon
    sf::Vector2u desktop = sf::VideoMode::getDesktopMode().size;
    float aspect = LOGICAL_W / LOGICAL_H;
    unsigned int winH = static_cast<unsigned int>(desktop.y * 0.88f);
    unsigned int winW = static_cast<unsigned int>(winH * aspect);
    if (winW > static_cast<unsigned int>(desktop.x * 0.90f)) {
        winW = static_cast<unsigned int>(desktop.x * 0.90f);
        winH = static_cast<unsigned int>(winW / aspect);
    }
    const float MARGIN_X = 65.f;
    const float CONTENT_W = LOGICAL_W - (MARGIN_X * 2.f);
    const float START_Y = 45.f;
    const float ROW_STEP = 156.f;
    const float BOX_H = 66.f;
    const float BOX_OFFSET_Y = 45.f;
    const float GAP_X = 20.f;
    Paquete datos = {1024, 2, 750, 1, 256, 10};
    sf::RenderWindow window(
        sf::VideoMode({winW, winH}),
        "Configuracion",
        sf::Style::Titlebar | sf::Style::Close
    );
    sf::View view(sf::FloatRect({0.f, 0.f}, {LOGICAL_W, LOGICAL_H}));
    window.setView(view);
    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) return {0, 0, 0, 0, 0, 0};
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
    float y = START_Y;
    for (auto& g : grupos) {
        float w = (CONTENT_W - (g.opciones.size() - 1) * GAP_X) / g.opciones.size();
        float x = MARGIN_X;
        for (auto& op : g.opciones) {
            op.caja.setSize({w, BOX_H});
            op.caja.setPosition({x, y + BOX_OFFSET_Y});
            op.caja.setOutlineThickness(2.5f);
            op.caja.setOutlineColor(sf::Color::White);
            x += w + GAP_X;
        }
        y += ROW_STEP;
    }
    for (auto& c : campos) {
        c.caja.setSize({CONTENT_W, BOX_H});
        c.caja.setPosition({MARGIN_X, y + BOX_OFFSET_Y});
        c.caja.setFillColor(sf::Color(71, 72, 116));
        c.caja.setOutlineThickness(2.5f);
        y += ROW_STEP;
    }
    const float BTN_W = 185.f;
    const float BTN_H = 64.f;
    const float BTN_Y = LOGICAL_H - 115.f;
    const float BTN_SAVE_X = LOGICAL_W - MARGIN_X - BTN_W;
    const float BTN_CLOSE_X = BTN_SAVE_X - BTN_W - 24.f;
    sf::RectangleShape btnCerrar({BTN_W, BTN_H}), btnGuardar({BTN_W, BTN_H});
    btnCerrar.setPosition({BTN_CLOSE_X, BTN_Y});
    btnCerrar.setFillColor(sf::Color(175, 47, 55));
    btnGuardar.setPosition({BTN_SAVE_X, BTN_Y});
    btnGuardar.setFillColor(sf::Color(53, 166, 0));
    int campoActivo = -1;
    auto dibujarTexto = [&](const std::string& str, sf::Vector2f centro, unsigned int tam, sf::Color col) {
        sf::Text t(font, str, tam);
        t.setFillColor(col);
        auto b = t.getLocalBounds();
        t.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
        t.setPosition(centro);
        window.draw(t);
    };
    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                datos.memSize = 0;
                window.close();
            }
            if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouseBtn->button == sf::Mouse::Button::Left) {
                    sf::Vector2f pos = window.mapPixelToCoords(mouseBtn->position);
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
            }
            if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
                if (campoActivo != -1) {
                    if (textEntered->unicode == 8 && !campos[campoActivo].valor.empty()) {
                        campos[campoActivo].valor.pop_back();
                    } else if (textEntered->unicode >= '0' && textEntered->unicode <= '9' && campos[campoActivo].valor.size() < 6) {
                        campos[campoActivo].valor += static_cast<char>(textEntered->unicode);
                    }
                }
            }
        }

        window.clear(sf::Color(30, 30, 30));
        float ty = START_Y;
        for (auto& g : grupos) {
            sf::Text titulo(font, g.titulo, 27);
            titulo.setFillColor(sf::Color::White);
            titulo.setPosition({MARGIN_X, ty});
            window.draw(titulo);
            for (size_t i = 0; i < g.opciones.size(); i++) {
                bool sel = (static_cast<int>(i) == g.seleccionada);
                g.opciones[i].caja.setFillColor(sel ? sf::Color::White : sf::Color(71, 72, 116));
                window.draw(g.opciones[i].caja);
                auto p = g.opciones[i].caja.getPosition();
                auto s = g.opciones[i].caja.getSize();
                dibujarTexto(g.opciones[i].texto, {p.x + s.x / 2.f, p.y + s.y / 2.f}, 23, sel ? sf::Color::Black : sf::Color::White);
            }
            ty += ROW_STEP;
        }
        for (size_t i = 0; i < campos.size(); i++) {
            sf::Text titulo(font, campos[i].titulo, 27);
            titulo.setFillColor(sf::Color::White);
            titulo.setPosition({MARGIN_X, ty});
            window.draw(titulo);
            bool activo = (static_cast<int>(i) == campoActivo);
            bool invalido = campos[i].valor.empty() || std::stoi(campos[i].valor) < 1;
            campos[i].caja.setOutlineColor(invalido ? sf::Color(200, 40, 40) : (activo ? sf::Color(50, 120, 210) : sf::Color(70, 70, 70)));
            window.draw(campos[i].caja);
            sf::Text val(font, campos[i].valor + (activo ? "|" : ""), 24);
            val.setFillColor(sf::Color::White);
            val.setPosition({MARGIN_X + 18.f, ty + BOX_OFFSET_Y + 17.f});
            window.draw(val);
            ty += ROW_STEP;
        }

        window.draw(btnCerrar);
        window.draw(btnGuardar);
        dibujarTexto("Cerrar", {BTN_CLOSE_X + BTN_W / 2.f, BTN_Y + BTN_H / 2.f}, 23, sf::Color::White);
        dibujarTexto("Guardar", {BTN_SAVE_X + BTN_W / 2.f, BTN_Y + BTN_H / 2.f}, 23, sf::Color::White);
        window.display();
    }
    return datos;
}