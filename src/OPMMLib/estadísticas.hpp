#pragma once

struct Estadisticas
{
	int procesosAtendidos = 0;		// procesos que terminaron por completo
	double tiempoMedioAtencion = 0; // promedio de ciclos desde que el proceso entra a memoria hasta que termina
	double ocupacionPromedio = 0;	// % promedio de memoria ocupada por procesos (se mide al final de cada ciclo)
};
