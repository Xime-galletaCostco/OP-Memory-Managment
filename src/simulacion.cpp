#include <iostream>
#include <cstdio>
#include <list>
#include <queue>
#include <string>

#include "..\Lib\simulacion.hpp"
#include "..\Lib\roundRobin.hpp"
#include "..\Lib\printList.hpp"
#include "..\Lib\imprimirListaRR.hpp"

void ejecutarSimulacion(std::list<Bloque> &memoria, Paquete datos)
{
    simulacionCallback callbackCLI = [](
                                         int ciclo,
                                         const Paquete &paquete,
                                         const std::list<Bloque> &bloques,
                                         const std::queue<Proceso> &mainqueue,
                                         const Proceso &procesoNuevo,
                                         const std::string &mensajeEvento) -> bool
    {
        std::cout << "\n--- Ciclo: " << ciclo << ", Ajuste: "
                  << ((paquete.allocatorFlag == 1) ? "Primer Ajuste" : "Peor Ajuste")
                //   << ", Velocidad: " << paquete.velocidad_ms << " ms/ciclo" fue para debug
                  << " ---\n";

        // [EVENTOS] mostrar el proceso que intenta entrar a memoria
        if (!mensajeEvento.empty())
        {
            std::cout << mensajeEvento;
        }

        std::cout << "Memoria: ";
        printList(const_cast<std::list<Bloque> &>(bloques));
        std::cout << "\n";

        std::cout << "Cola RR: ";
        imprimirListaRR(const_cast<std::queue<Proceso> &>(mainqueue));
        std::cout << "\n\n";

        return true;
    };

    // Estadísticas finales
    Estadisticas stats = roundRobin(memoria, datos, callbackCLI);

    std::cout << "\n--- Estadisticas ---\n";
    std::cout << "Numero total de procesos atendidos: " << stats.procesosAtendidos << "\n";
    printf("Tiempo medio de atencion a procesos: %.2f ciclos\n", stats.tiempoMedioAtencion);
    printf("Porcentaje de ocupacion de memoria: %.1f %%\n\n", stats.ocupacionPromedio);
}