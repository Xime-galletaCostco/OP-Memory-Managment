/*
funcion round robin por Zachenleth
a diferencia del codigo de alex, aqui no utilice la linea "using namespace std;" por costumbre.
en su lugar use std::--- antes de cada sentencia como queue, stack o cout para llamarlas individualmente (si se requiere cambiar no hay problema)
*/

#include <iostream>
#include <map>
#include <string>
#include <iterator>
// Cabeceras para el delay (las tome del codigo de alexander)
#include <chrono>
#include <thread>
// Cabeceras propias
#include "OPMMLib\procesos.hpp"	  // aqui se define el tipo de dato Proceso que es una struct
#include "OPMMLib\printQueue.hpp" // contiene la funcion que imprime la memoria de izq a der ultimo a primer elemento respectivamente
#include "OPMMLib\primerAjuste.hpp"
#include "OPMMLib\peorAjuste.hpp"
#include "OPMMLib\printList.hpp"   //imprimir la memoria
#include "OPMMLib\SPresionada.hpp" //Para que el usuario pare la ejecución
#include "OPMMLib\menuPrincipal.hpp"
#include "OPMMLib\config.hpp"
#include "OPMMLib\imprimirListaRR.hpp"
#include "OPMMLib\roundRobin.hpp"
#include "OPMMLib\estadísticas.hpp"

Estadisticas roundRobin(std::list<Bloque> &memoria, Paquete datos,simulacionCallback onUpdate)
{
	// variables de round robin
	int sig_id = 0;
	int ciclo = 0;		// ciclo ;)
	bool salir = false; // Bandera para la salida
	Proceso procesoNuevo;
	// [ESTADISTICAS] variables para calcular las estadisticas del requerimiento
	Estadisticas stats;				 // resultado que se regresa al terminar la simulacion
	std::map<int, int> cicloIngreso; // id del proceso -> ciclo en que entro a memoria
	long long sumaAtencion = 0;		 // suma de los ciclos de atencion de los procesos terminados
	double sumaOcupacion = 0;		 // suma del % de memoria ocupada medido en cada ciclo
	int ciclosMedidos = 0;			 // ciclos en los que se midio la ocupacion

	std::queue<Proceso> mainQueue; // cola de procesos listos (se puede renombrar a readyQueue si se implementa la bloquedQueue)
	/*Alguna vez aqui habian variables y couts, ya no mas*/
	std::queue<Proceso> newQueue;
	// aqui quiten esto linea 27
	// newQueue = procesos(procesosCant); // aqui se llena la cola, se llama a la funcion de alex mandando como parametro la cantidad de procesos deseada

	do
	{
		std::cout << "\n--- Ciclo: " << ciclo << ", Ajuste: ";
		if (datos.allocatorFlag == 1)
		{
			std::cout << "Primer Ajuste ---";
		}
		else if (datos.allocatorFlag == 2)
		{
			std::cout << "Peor Ajuste ---";
		}
		ciclo++;
		std::string mensajeEvento="";
		int cicloActual = ciclo - 1; // [ESTADISTICAS] numero de ciclo que se muestra en pantalla
		procesoNuevo = procesos(datos.maxSize, datos.procQuantum);
		procesoNuevo.id = ++sig_id;
		newQueue.push(procesoNuevo);
		// NO MUEVAN LA LOGICA DE LOS AJUSTES CON ESO YA ESTA BIEN (Solo se movio la impresion)

		// debug, modificacion de el orden para imprimir
		size_t tamAntes = mainQueue.size();		 // [ESTADISTICAS] para detectar si el proceso entro a memoria
		Proceso intento = newQueue.front();		 // [EVENTOS] proceso que intenta entrar (el que imprime "Entra Proceso")
		if (!newQueue.empty())
		{
			std::cout << "\nEntra Proceso: ";
			printProcess(newQueue.front());
			std::cout << "\nMemoria: ";
			if (datos.allocatorFlag == 1)
			{
				if (primerAjuste(memoria, newQueue.front()))
				{
					printList(memoria);
					mainQueue.push(newQueue.front());
					newQueue.pop();
				}
				else
				{
					printList(memoria);
				}
			}
			else if (datos.allocatorFlag == 2)
			{
				if (peorAjuste(memoria, newQueue.front()))
				{
					printList(memoria);
					mainQueue.push(newQueue.front());
					newQueue.pop();
				}
				else
				{
					printList(memoria);
				}
			}
		} // cierre de condicional para colocacion, es para que no nos confundamos
		// [ESTADISTICAS] si la cola de listos crecio, el proceso entro a memoria en este ciclo
		if (mainQueue.size() > tamAntes)
		{
			cicloIngreso[mainQueue.back().id] = cicloActual;
		}
		// [EVENTOS] salida "Entra Proceso" de este ciclo (misma que la consola)
		mensajeEvento += "Entra Proceso: [" + std::to_string(intento.id) + ", " + std::to_string(intento.tam) + ", " + std::to_string(intento.cuanto) + "]\n";
		// bloque interfaz
		// debug de bloque interfaz para que cuadre la salida esperada
		if (mainQueue.empty())
		{
			break;
		} // si no hay ninguno por atender pues se sale
		std::cout << "\n> Atendiendo proceso: [" << mainQueue.front().id << "," << mainQueue.front().tam << "," << mainQueue.front().cuanto << "]" << std::endl;

		// [EVENTOS] salida "Atendiendo proceso" de este ciclo (misma que la consola)
		mensajeEvento += "Atendiendo proceso: [" + std::to_string(mainQueue.front().id) + "," + std::to_string(mainQueue.front().tam) + "," + std::to_string(mainQueue.front().cuanto) + "]\n";

		// bloque bucle(se fue el bucle, ahora solo resta el cuanto):
		mainQueue.front().cuanto -= datos.sysQuantum; // aqui se le resta el quantum al proceso que esta en la cabeza de la cola

		if (mainQueue.front().cuanto > 0)
		{
			if (mainQueue.front().cuanto >0)
			{
				Proceso temp = mainQueue.front();
				mainQueue.pop();
				mainQueue.push(temp);

				// Debug sincronizar cuanto en la lista e imprimir
				for (auto &b : memoria)
				{
					if (!b.estado && b.process.id == temp.id)
					{
						b.process.cuanto = temp.cuanto;
						break;
					}
				}
			}
			imprimirListaRR(mainQueue);
		}
		else
		{
			int idTerminado = mainQueue.front().id;
			// debug crear lo necesario para imprimir la salida buscada
			int tamTerminado = mainQueue.front().tam;
			mainQueue.pop();

			imprimirListaRR(mainQueue);
			std::cout << "\nDescargando proceso: [" << idTerminado << "," << tamTerminado << "," << "0]" << std::endl;
			for (const auto &b : memoria)
			{
				if (!b.estado && b.process.id == idTerminado)
				{
					std::cout << "[0," << b.size << ",0]";
				}
				else
				{
					std::cout << "[" << b.process.id << "," << b.size << "," << b.process.cuanto << "]";
				}
			}
			std::cout << std::endl;
			// [EVENTOS] huecos contiguos que se van a condensar: el que deja el proceso mas sus vecinos libres
			std::string huecosCondensados = "";
			int cantidadHuecos = 0; // [EVENTOS] cuantos huecos contiguos hay (el que deja el proceso + sus vecinos libres)
			auto bloqueLiberado = memoria.begin();
			while (bloqueLiberado != memoria.end() && !(!bloqueLiberado->estado && bloqueLiberado->process.id == idTerminado))
			{
				++bloqueLiberado;
			}
			if (bloqueLiberado != memoria.end())
			{
				auto primerHueco = bloqueLiberado;
				auto ultimoHueco = bloqueLiberado;
				while (primerHueco != memoria.begin() && std::prev(primerHueco)->estado)
				{
					--primerHueco;
				}
				while (std::next(ultimoHueco) != memoria.end() && std::next(ultimoHueco)->estado)
				{
					++ultimoHueco;
				}
				for (auto it = primerHueco; it != std::next(ultimoHueco); ++it)
				{
					huecosCondensados += "[0," + std::to_string(it->size) + ",0]";
					cantidadHuecos++;
				}
			}
			liberarMemoria(memoria, idTerminado); // aqui ya sacamos ese proceso de la cola de listos y de ram
			//Debug de 26 de noviembre arreglando condensaciones pendientes si la memoria no se limpia bien
			liberarDeVerdad(memoria);
			std::cout << "Condensando huecos: ";
			printList(memoria);
			// [EVENTOS] salidas "Descargando proceso" y "Condensando huecos" de este ciclo (mismas que la consola)
			mensajeEvento += "Descargando proceso: [" + std::to_string(idTerminado) + "," + std::to_string(tamTerminado) + ",0]\n";
			if (cantidadHuecos > 1) // [EVENTOS] solo se muestra si de verdad hay huecos contiguos que se unen
			{
				mensajeEvento += "Condensando huecos: " + huecosCondensados + "\n";
			}
			// [ESTADISTICAS] proceso atendido por completo y su tiempo de atencion (ciclos desde que entro a memoria hasta que termino)
			stats.procesosAtendidos++;
			sumaAtencion += cicloActual - cicloIngreso[idTerminado] + 1;
		}
		// [ESTADISTICAS] porcentaje de memoria ocupada por procesos al terminar este ciclo
		int ocupadoKB = 0;
		for (const auto &b : memoria)
		{
			if (!b.estado)
			{
				ocupadoKB += b.size;
			}
		}
		sumaOcupacion += 100.0 * ocupadoKB / datos.memSize;
		ciclosMedidos++;
		if(onUpdate){//si tenemos activado lo de graficos
			if (!onUpdate(ciclo - 1, datos, memoria, mainQueue, procesoNuevo, mensajeEvento)){//justo se ejecuta la funcion o ese pase de datos y si el usuario cierra la ventana ppues se desactiva lo de observar
        		salir = true;
        		break;
    		}
		}
		std::this_thread::sleep_for(std::chrono::milliseconds(datos.velocidad_ms));

		std::cout << std::endl;
		if (SPresionada())
		{ // aquí se verifica por segunda vez, en el ciclo de los bloques
			salir = true;
			break;
		}
	} while (!salir);
	if (salir)
	{
		std::cout << "\nEjecucion detenida por el usuario\n" << std::endl;
	}
	// [ESTADISTICAS] valores finales que se regresan
	if (stats.procesosAtendidos > 0)
	{
		stats.tiempoMedioAtencion = static_cast<double>(sumaAtencion) / stats.procesosAtendidos;
	}
	if (ciclosMedidos > 0)
	{
		stats.ocupacionPromedio = sumaOcupacion / ciclosMedidos;
	}
	return stats;
}