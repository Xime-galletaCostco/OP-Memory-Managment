#pragma once
#include<list>//para la memoria en graficos
#include <queue>//para la lista RR en graficos
#include<string>//para los demas datos dentro de graficos
#include <functional>//la funcion callback
#include "config.hpp"
#include "menuPrincipal.hpp"
#include "procesos.hpp"
#include "estadísticas.hpp"

using simulacionCallback=std::function<bool(
    int ciclo,
    const Paquete& datos,
    const std::list<Bloque>&memoria,
    const std::queue<Proceso>& mainQueue,
    const Proceso &entrante,
    const std::string & mensajeEvento

)>;

Estadisticas roundRobin(std::list <Bloque>&memoria, Paquete datos,simulacionCallback onUpdate=nullptr);