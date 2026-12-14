#include <SFML/Graphics.hpp>
#include "..\Lib\simulacion.hpp"
#include "..\Lib\roundRobin.hpp"
#include <queue>
#include <vector>
#include <cmath> //para el circulo de rr
#include <string>
#include <cstdio> //para los estados de los procesos

void ejecutarSimulacion(std::list<Bloque> &memoria, Paquete datos)
{
    // pegamos lo de menu principal para mantener medidas
    const float LOGICAL_W = 900.f;
    const float LOGICAL_H = 1150.f;
    sf::Vector2u desktop = sf::VideoMode::getDesktopMode().size;
    float aspect = LOGICAL_W / LOGICAL_H;
    unsigned int winH = static_cast<unsigned int>(desktop.y * 0.88f);
    unsigned int winW = static_cast<unsigned int>(winH * aspect);
    if (winW > static_cast<unsigned int>(desktop.x * 0.90f))
    {
        winW = static_cast<unsigned int>(desktop.x * 0.90f);
        winH = static_cast<unsigned int>(winW / aspect);
    }
    sf::RenderWindow window(
        sf::VideoMode({winW, winH}),
        "Simulacion - Round Robin y Memoria",
        sf::Style::Titlebar | sf::Style::Close);
    sf::View view(sf::FloatRect({0.f, 0.f}, {LOGICAL_W, LOGICAL_H}));
    window.setView(view);
    window.setFramerateLimit(60); // la ventana se redibuja varias veces por segundo mientras espera entre ciclos

    // Como esta fuente se usa en la memoria y en RR la cambie de lugar para que sirva para las 2 (Z)
    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
    }

    // seccion para imprimir ciclo y tipo de ajuste
    const float CICLO_X = 30.f;
    const float CICLO_Y = 30.f;
    const float CICLO_W = 840.f;
    const float CICLO_H = 50.f;
    sf::RectangleShape rectCiclo({CICLO_W, CICLO_H});
    rectCiclo.setPosition({CICLO_X, CICLO_Y});
    rectCiclo.setFillColor(sf::Color(71, 72, 116));
    rectCiclo.setOutlineThickness(3.f);
    sf::Text textoCiclo(font, "Ciclo: 0", 24);
    textoCiclo.setFillColor(sf::Color::White);
    sf::Text textoAjuste(font, "Ajuste: ", 24);
    textoAjuste.setFillColor(sf::Color::White);
    sf::FloatRect boundsCiclo = textoCiclo.getLocalBounds();
    textoCiclo.setOrigin({boundsCiclo.position.x + boundsCiclo.size.x / 2.f, boundsCiclo.position.y + boundsCiclo.size.y / 2.f});
    sf::FloatRect boundsAjuste = textoAjuste.getLocalBounds();
    textoAjuste.setOrigin({boundsAjuste.position.x + boundsAjuste.size.x / 2.f, boundsAjuste.position.y + boundsAjuste.size.y / 2.f});

    // seccion para la memoria
    const float MEM_X = 30.f;
    const float MEM_Y = 95.f;
    const float MEM_W = 270.f;
    const float MEM_H = 730.f;
    sf::RectangleShape rectMem({MEM_W, MEM_H});
    rectMem.setPosition({MEM_X, MEM_Y});
    rectMem.setFillColor(sf::Color(71, 72, 116));
    rectMem.setOutlineThickness(3.f);
    rectMem.setOutlineColor(sf::Color::White);
    sf::Text tituloMem(font, "MEMORIA", 26);
    tituloMem.setFillColor(sf::Color::White);
    sf::FloatRect boundsMem = tituloMem.getLocalBounds();
    tituloMem.setOrigin({boundsMem.position.x + boundsMem.size.x / 2.f, boundsMem.position.y + boundsMem.size.y / 2.f});
    tituloMem.setPosition({MEM_X + MEM_W / 2.f, MEM_Y + 30.f});

    // seccion para round robin
    sf::RectangleShape circuloRR({540.f, 730.f});
    circuloRR.setPosition({330.f, 95.f});
    circuloRR.setFillColor(sf::Color(71, 72, 116));
    circuloRR.setOutlineThickness(3.f);
    circuloRR.setOutlineColor(sf::Color::White);
    sf::Text tituloRR(font, "ROUND ROBIN", 26);
    tituloRR.setFillColor(sf::Color::White);
    sf::FloatRect bounds = tituloRR.getLocalBounds();
    tituloRR.setOrigin({bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f});
    tituloRR.setPosition({330.f + 540.f / 2.f, 95.f + 30.f});

    // rectángulo de debajo del round Robin y la memoria. izquierda son salidas de procesos y derecha los botones +, - y finalizar
    const float PANEL_X = 30.f;
    const float PANEL_Y = 845.f;
    const float PANEL_W = 840.f;
    const float PANEL_H = 270.f;
    const float MITAD_X = PANEL_X + PANEL_W / 2.f;
    sf::RectangleShape panelSim({PANEL_W, PANEL_H});
    panelSim.setPosition({PANEL_X, PANEL_Y});
    panelSim.setFillColor(sf::Color(71, 72, 116));
    panelSim.setOutlineThickness(3.f);
    panelSim.setOutlineColor(sf::Color::White);
    sf::RectangleShape divisor({3.f, PANEL_H - 30.f});
    divisor.setPosition({MITAD_X - 1.5f, PANEL_Y + 15.f});
    divisor.setFillColor(sf::Color::White);
    // botones de la mitad derecha
    const float DER_X = MITAD_X + 15.f;
    const float DER_W = PANEL_W / 2.f - 30.f;
    const float BTN_VEL_W = (DER_W - 20.f) / 2.f;
    const float BTN_ALTO = 76.f;
    sf::RectangleShape btnMas({BTN_VEL_W, BTN_ALTO});
    btnMas.setPosition({DER_X, PANEL_Y + 70.f});
    btnMas.setFillColor(sf::Color(53, 166, 0));
    sf::RectangleShape btnMenos({BTN_VEL_W, BTN_ALTO});
    btnMenos.setPosition({DER_X + BTN_VEL_W + 20.f, PANEL_Y + 70.f});
    btnMenos.setFillColor(sf::Color(55, 110, 200));
    sf::RectangleShape btnFinalizar({DER_W, BTN_ALTO});
    btnFinalizar.setPosition({DER_X, PANEL_Y + 70.f + BTN_ALTO + 15.f});
    btnFinalizar.setFillColor(sf::Color(175, 47, 55));
    // velocidad de la simulacion es el retardo entre ciclos, no el cuanto (importante)
    const int VEL_MIN = 50;
    const int VEL_MAX = 3000;
    const int VEL_PASO = 100;
    int velocidad = datos.velocidad_ms;
    Paquete datosRR = datos;
    datosRR.velocidad_ms = 0; // el retardo lo controla esta ventana (asi los botones responden al instante)

    // mismo dibujarTexto del menu principal
    auto dibujarTexto = [&](const std::string &str, sf::Vector2f centro, unsigned int tam, sf::Color col)
    {
        sf::Text t(font, str, tam);
        t.setFillColor(col);
        sf::FloatRect b = t.getLocalBounds();
        t.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
        t.setPosition(centro);
        window.draw(t);
    };
    // parte un texto en renglones para que quepa en un ancho (corta en espacios o al cerrar un bloque ])
    auto ajustarTexto = [&](const std::string &str, float anchoMax, unsigned int tam)
    {
        std::string resultado, linea;
        for (char c : str)
        {
            linea += c;
            sf::Text t(font, linea, tam);
            if (t.getLocalBounds().size.x > anchoMax && linea.size() > 1)
            {
                size_t corte = linea.find_last_of(" ]");
                std::string resto;
                if (corte != std::string::npos && corte + 1 < linea.size())
                {
                    resto = linea.substr(corte + 1);
                    linea = linea.substr(0, corte + 1);
                }
                else
                {
                    resto = std::string(1, c);
                    linea.pop_back();
                }
                resultado += linea + "\n";
                linea = resto;
            }
        }
        return resultado + linea;
    };

    simulacionCallback callback = [&](
                                      int ciclo,
                                      const Paquete &paquete,
                                      const std::list<Bloque> &bloques,
                                      const std::queue<Proceso> &mainqueue,
                                      const Proceso &,
                                      const std::string &mensajeEvento) -> bool
    {
        // AQUI VAMOS A DIBUJAR TODO USENLO A PARTIR DE AQUI
        sf::Clock reloj; // mide el retardo entre ciclos
        do
        { // se redibuja y se atienden los clics hasta que pase el retardo (velocidad)
            while (const auto event = window.pollEvent())
            {
                if (event->is<sf::Event::Closed>())
                {
                    window.close();
                    return false;
                }
                if (const auto *key = event->getIf<sf::Event::KeyPressed>())
                {
                    if (key->code == sf::Keyboard::Key::S)
                    {
                        window.close();
                        return false;
                    }
                }
                if (const auto *mouseBtn = event->getIf<sf::Event::MouseButtonPressed>())
                {
                    if (mouseBtn->button == sf::Mouse::Button::Left)
                    {
                        sf::Vector2f pos = window.mapPixelToCoords(mouseBtn->position);
                        if (btnMas.getGlobalBounds().contains(pos))
                        { //+ = mas rapido = menos retardo
                            velocidad = std::max(VEL_MIN, velocidad - VEL_PASO);
                        }
                        if (btnMenos.getGlobalBounds().contains(pos))
                        { //- = mas lento = mas retardo
                            velocidad = std::min(VEL_MAX, velocidad + VEL_PASO);
                        }
                        if (btnFinalizar.getGlobalBounds().contains(pos))
                        {
                            return false; // termina la simulacion; la ventana sigue abierta para mostrar las estadisticas
                        }
                    }
                }
            }

            if (!window.isOpen())
                return false;

            window.clear(sf::Color(30, 30, 30));

            window.draw(rectCiclo);
            std::string etiquetaCiclo = "Ciclo: " + std::to_string(ciclo) + ", Ajuste: " + ((paquete.allocatorFlag == 1) ? "Primer Ajuste" : "Peor Ajuste");
            sf::Text textoCiclo(font, etiquetaCiclo, 24);
            textoCiclo.setFillColor(sf::Color::White);
            sf::FloatRect boundsCiclo = textoCiclo.getLocalBounds();
            textoCiclo.setOrigin({boundsCiclo.position.x + boundsCiclo.size.x / 2.f, boundsCiclo.position.y + boundsCiclo.size.y / 2.f});
            textoCiclo.setPosition({CICLO_X + CICLO_W / 2.f, CICLO_Y + CICLO_H / 2.f});
            window.draw(textoCiclo);

            window.draw(rectMem);
            window.draw(tituloMem);
            const float MEM_PADDING_X = MEM_X + 15.f;
            const float MEM_PADDING_Y = MEM_Y + 60.f;
            const float MEM_DIB_W = MEM_W - 30.f;
            const float MEM_DIB_H = MEM_H - 75.f;
            float yActual = MEM_PADDING_Y;
            for (const auto &bloque : bloques)
            {
                bool azul = (bloque.process.id % 2 == 0);
                sf::Color colorBloque = azul ? sf::Color(55, 110, 200) : sf::Color::White;
                sf::Color textoBloque = azul ? sf::Color::White : sf::Color(30, 30, 60);
                float alto = MEM_DIB_H * static_cast<float>(bloque.size) / static_cast<float>(paquete.memSize);
                sf::RectangleShape rect({MEM_DIB_W, alto});
                rect.setPosition({MEM_PADDING_X, yActual});
                if (bloque.estado)
                {
                    rect.setFillColor(sf::Color(50, 50, 90));
                }
                else
                {
                    rect.setFillColor(colorBloque);
                }
                rect.setOutlineColor(sf::Color::Black);
                rect.setOutlineThickness(2.f);
                window.draw(rect);
                if (!bloque.estado)
                {
                    std::string etiqueta = "P" + std::to_string(bloque.process.id) + " - " + std::to_string(bloque.size) + " KB - " + "C: " + std::to_string(bloque.process.cuanto);
                    unsigned int fontSize;
                    if (alto < 20.f)
                        fontSize = 0; // no se dibuja texto si es muy pequeño
                    else if (alto < 30.f)
                        fontSize = 12;
                    else
                        fontSize = 16;
                    sf::Text txt(font, etiqueta, fontSize);
                    txt.setFillColor(textoBloque);
                    sf::FloatRect b = txt.getLocalBounds();
                    txt.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
                    txt.setPosition({MEM_PADDING_X + MEM_DIB_W / 2.f, yActual + alto / 2.f});
                    window.draw(txt);
                }
                yActual += alto;
            }

            window.draw(circuloRR);
            window.draw(tituloRR);
            std::queue<Proceso> copiarr = mainqueue;
            std::vector<Proceso> recorrerRR; // aqui se copia a un vector para poder tener el total y asi calcular e iterar
            while (!copiarr.empty())
            {
                recorrerRR.push_back(copiarr.front());
                copiarr.pop();
            }
            sf::Vector2f centro(600.f, 480.f);
            float radio = 200.f;
            const float PI = 3.14159256f;
            sf::Text textoBack(font, "BACK", 18);
            sf::Text textoFront(font, "FRONT", 18);
            textoBack.setFillColor(sf::Color::White);
            textoFront.setFillColor(sf::Color::White);
            textoBack.setPosition({centro.x - 95.f, centro.y - radio - 35.f});
            textoFront.setPosition({centro.x + 25.f, centro.y - radio - 35.f});
            window.draw(textoBack);
            window.draw(textoFront);
            // aqui ya vamos a empezar a dibujar el circulo
            if (!recorrerRR.empty())
            {
                float grados = 360.f / static_cast<float>(recorrerRR.size());
                float anguloactual = -90.f;
                sf::VertexArray lineas(sf::PrimitiveType::Lines); // para que se pongan las lineas bien ya esta predeterminado
                for (auto i = 0; i < recorrerRR.size(); i++)
                {
                    // para que se vea lindo voy a poner que si es par se dibuje de un color distinto
                    bool azul = (recorrerRR[i].id % 2 == 0);
                    sf::Color colorRebanada = azul ? sf::Color(55, 110, 200) : sf::Color::White;
                    sf::Color textoRebanada = azul ? sf::Color::White : sf::Color(30, 30, 60);
                    sf::VertexArray rebanada(sf::PrimitiveType::TriangleFan);
                    rebanada.append({centro, colorRebanada});
                    int pasos = 30;
                    for (int p = 0; p <= pasos; p++)
                    {
                        float ang = anguloactual + (grados * p / pasos);
                        float rad = ang * PI / 180.f;
                        rebanada.append({{centro.x + radio * std::cos(rad), centro.y + radio * std::sin(rad)}, colorRebanada});
                    }
                    window.draw(rebanada);
                    if (recorrerRR.size() > 1)
                    {
                        float radInicio = anguloactual * PI / 180.f;
                        lineas.append({centro, sf::Color(30, 30, 30)});
                        lineas.append({{centro.x + radio * std::cos(radInicio), centro.y + radio * std::sin(radInicio)}, sf::Color(30, 30, 30)});
                    }
                    float radMedio = (anguloactual + grados / 2.f) * PI / 180.f;
                    std::string etiqueta = "P" + std::to_string(recorrerRR[i].id) + "\n" + std::to_string(recorrerRR[i].tam) + " KB\n" + "C: " + std::to_string(recorrerRR[i].cuanto);

                    sf::Text txt(font, etiqueta, 16);
                    txt.setFillColor(textoRebanada);

                    sf::FloatRect b = txt.getLocalBounds();
                    txt.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
                    txt.setPosition({centro.x + (radio * 0.62f) * std::cos(radMedio),
                                     centro.y + (radio * 0.62f) * std::sin(radMedio)});
                    window.draw(txt);
                    anguloactual += grados;
                }
                if (recorrerRR.size() > 1)
                {
                    window.draw(lineas);
                }
            }
            else
            {
                sf::CircleShape circuloVacio(radio);
                circuloVacio.setOrigin({radio, radio});
                circuloVacio.setPosition(centro);
                circuloVacio.setFillColor(sf::Color(50, 50, 90));
                circuloVacio.setOutlineThickness(3.f);
                circuloVacio.setOutlineColor(sf::Color::White);
                window.draw(circuloVacio);
            }

            // dentro del rectangulon de hasta abajo
            window.draw(panelSim);
            window.draw(divisor);
            // mitad izquierda: salidas que ocurren en este ciclo
            const unsigned int EVENTO_TAM = 18;
            const float EVENTO_X = PANEL_X + 15.f;
            const float EVENTO_W = PANEL_W / 2.f - 30.f;
            float yEvento = PANEL_Y + 15.f;
            size_t inicioLinea = 0;
            while (inicioLinea < mensajeEvento.size())
            {
                size_t finLinea = mensajeEvento.find('\n', inicioLinea);
                if (finLinea == std::string::npos)
                    finLinea = mensajeEvento.size();
                std::string linea = mensajeEvento.substr(inicioLinea, finLinea - inicioLinea);
                inicioLinea = finLinea + 1;
                if (linea.empty())
                    continue;
                sf::Color acento = sf::Color::White; // Condensando huecos
                if (linea.rfind("Entra", 0) == 0)
                    acento = sf::Color(53, 166, 0);
                else if (linea.rfind("Atendiendo", 0) == 0)
                    acento = sf::Color(55, 110, 200);
                else if (linea.rfind("Descargando", 0) == 0)
                    acento = sf::Color(175, 47, 55);
                std::string ajustada = ajustarTexto(linea, EVENTO_W - 30.f, EVENTO_TAM);
                size_t saltos = 0, posSalto = 0;
                while ((posSalto = ajustada.find('\n', posSalto)) != std::string::npos)
                {
                    saltos++;
                    if (saltos == 3)
                    { // maximo 3 renglones por salida
                        ajustada = ajustada.substr(0, posSalto) + "...";
                        break;
                    }
                    posSalto++;
                }
                float alto = 14.f + (saltos + 1) * font.getLineSpacing(EVENTO_TAM);
                if (yEvento + alto > PANEL_Y + PANEL_H - 10.f)
                    break;
                sf::RectangleShape tarjeta({EVENTO_W, alto});
                tarjeta.setPosition({EVENTO_X, yEvento});
                tarjeta.setFillColor(sf::Color(50, 50, 90));
                window.draw(tarjeta);
                sf::RectangleShape franja({8.f, alto});
                franja.setPosition({EVENTO_X, yEvento});
                franja.setFillColor(acento);
                window.draw(franja);
                sf::Text textoEvento(font, ajustada, EVENTO_TAM);
                textoEvento.setFillColor(sf::Color::White);
                textoEvento.setPosition({EVENTO_X + 20.f, yEvento + 6.f});
                window.draw(textoEvento);
                yEvento += alto + 8.f;
            }
            // mitad derecha: velocidad y finalizar
            dibujarTexto("Velocidad de simulacion", {DER_X + DER_W / 2.f, PANEL_Y + 35.f}, 24, sf::Color::White);
            window.draw(btnMas);
            window.draw(btnMenos);
            window.draw(btnFinalizar);
            dibujarTexto("+", {DER_X + BTN_VEL_W / 2.f, PANEL_Y + 70.f + BTN_ALTO / 2.f}, 48, sf::Color::White);
            dibujarTexto("-", {DER_X + BTN_VEL_W + 20.f + BTN_VEL_W / 2.f, PANEL_Y + 70.f + BTN_ALTO / 2.f}, 48, sf::Color::White);
            dibujarTexto("FINALIZAR", {DER_X + DER_W / 2.f, PANEL_Y + 70.f + BTN_ALTO + 15.f + BTN_ALTO / 2.f}, 26, sf::Color::White);

            window.display();
        } while (reloj.getElapsedTime().asMilliseconds() < velocidad);
        return true;
    };
    Estadisticas stats = roundRobin(memoria, datosRR, callback);

    // ventana de estadisticas (se muestra al finalizar; si cerraron la ventana con la X se regresa directo al menu, puedo cambiar eso)
    if (window.isOpen())
    {
        const float MARGIN_X = 65.f;
        const float CONTENT_W = LOGICAL_W - (MARGIN_X * 2.f);
        const float BTN_W = 185.f;
        const float BTN_H = 64.f;
        const float BTN_Y = LOGICAL_H - 115.f;
        sf::RectangleShape btnVolver({BTN_W, BTN_H});
        btnVolver.setPosition({LOGICAL_W - MARGIN_X - BTN_W, BTN_Y});
        btnVolver.setFillColor(sf::Color(53, 166, 0));
        char buffer[32];
        std::vector<std::string> etiquetas = {
            "Numero total de procesos atendidos",
            "Tiempo medio de atencion a procesos",
            "Porcentaje de ocupacion de memoria"};
        std::vector<std::string> valores;
        valores.push_back(std::to_string(stats.procesosAtendidos));
        std::snprintf(buffer, sizeof(buffer), "%.2f ciclos", stats.tiempoMedioAtencion);
        valores.push_back(buffer);
        std::snprintf(buffer, sizeof(buffer), "%.1f %%", stats.ocupacionPromedio);
        valores.push_back(buffer);
        while (window.isOpen())
        {
            while (const auto event = window.pollEvent())
            {
                if (event->is<sf::Event::Closed>())
                {
                    window.close();
                }
                if (const auto *mouseBtn = event->getIf<sf::Event::MouseButtonPressed>())
                {
                    if (mouseBtn->button == sf::Mouse::Button::Left)
                    {
                        sf::Vector2f pos = window.mapPixelToCoords(mouseBtn->position);
                        if (btnVolver.getGlobalBounds().contains(pos))
                        {
                            window.close(); // regresa al menu principal
                        }
                    }
                }
            }
            if (!window.isOpen())
                break;
            window.clear(sf::Color(30, 30, 30));
            dibujarTexto("ESTADISTICAS", {LOGICAL_W / 2.f, 85.f}, 40, sf::Color::White);
            for (int i = 0; i < 3; i++)
            {
                float y = 190.f + i * 280.f;
                sf::RectangleShape tarjeta({CONTENT_W, 250.f});
                tarjeta.setPosition({MARGIN_X, y});
                tarjeta.setFillColor(sf::Color(71, 72, 116));
                tarjeta.setOutlineThickness(3.f);
                tarjeta.setOutlineColor(sf::Color::White);
                window.draw(tarjeta);
                dibujarTexto(etiquetas[i], {LOGICAL_W / 2.f, y + 60.f}, 28, sf::Color::White);
                dibujarTexto(valores[i], {LOGICAL_W / 2.f, y + 150.f}, 64, sf::Color::White);
            }
            window.draw(btnVolver);
            dibujarTexto("Volver al menu", {LOGICAL_W - MARGIN_X - BTN_W / 2.f, BTN_Y + BTN_H / 2.f}, 23, sf::Color::White);
            window.display();
        }
    }
}
