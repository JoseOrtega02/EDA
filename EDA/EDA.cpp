// EDA.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "Cola.h"

struct Cajero {
	Cola colaClientes;
	int tiempoAtencion;
	int tiempoRestante;	
};

bool llegaCliente() {
	int r = rand() % 2;
	return r == 0;
}

int main()
{
	srand(static_cast<unsigned int>(time(0)));

	Cajero cajeros[3] = { {Cola(120),5,5}, {Cola(120),3,3},{Cola(120),4,4} };

	int tiempoSimulacion = 120;
	int reloj = 0;

	int tiempoMaxEspera = 0;
	int cantClientesAtendidos = 0;
	int cantClientesNoAtendidos = 0;
	int promedioEspera = 0;
	int promedioEsperaNoAtendidos = 0;
	std::cout << "Inicia la simulacion" << std::endl;
	//simulacion
	

	while (reloj < tiempoSimulacion) {
		if (llegaCliente()) {
			//caso que no hay nadie en las colas
			if (cajeros[0].colaClientes.getCantidad() == 0 ||
				cajeros[0].colaClientes.getCantidad() == 0 ||
				cajeros[0].colaClientes.getCantidad() == 0) {
				int num = rand() % 3;
				cajeros[num].colaClientes.insertar(reloj);
			}
			//caso que hay la misma cantidad de personas en las colas
			else if (cajeros[0].colaClientes.getCantidad() == cajeros[1].colaClientes.getCantidad() &&
				cajeros[0].colaClientes.getCantidad() == cajeros[2].colaClientes.getCantidad() &&
				cajeros[1].colaClientes.getCantidad() == cajeros[2].colaClientes.getCantidad()) {
				int num = rand() % 3;
				cajeros[num].colaClientes.insertar(reloj);
				//caso que hay una cola con menos personas
			}
			else {
				int min = cajeros[0].colaClientes.getCantidad();
				int num = 0;
				for (int i = 1; i < 3; i++) {
					if (cajeros[i].colaClientes.getCantidad() < min) {
						min = cajeros[i].colaClientes.getCantidad();
						num = i;
					}
				}
				cajeros[num].colaClientes.insertar(reloj);
			}	
		}
		//atencion de clientes
		for (int i = 0; i < 3; i++) {
			int atendido = cajeros[i].tiempoRestante;
			if (atendido == 0) {
				if (!cajeros[i].colaClientes.vacia()) {
					int tiempoIngreso = cajeros[i].colaClientes.suprimir();
					int tiempoEspera = reloj - tiempoIngreso;

					tiempoMaxEspera += tiempoEspera;
					cantClientesAtendidos++;
					cajeros[i].tiempoRestante--;
				}
				cajeros[i].tiempoRestante = cajeros[i].tiempoAtencion;
			}
			cajeros[i].tiempoRestante--;
		}
reloj++;
	}//final simulacion
	
	
	int esperaTotal = 0;


	for (int i = 0; i < 3; i++) {
		cantClientesNoAtendidos += cajeros[i].colaClientes.getCantidad();

		while (!cajeros[i].colaClientes.vacia()) {
			
			int tiempoIngreso = cajeros[i].colaClientes.suprimir();
			int tiempoEspera = reloj - tiempoIngreso;
			esperaTotal += tiempoEspera;
		}
	}
	std::cout << "finaliza el bucle anidado" << std::endl;
	std::cout << "Tiempo maximo de espera: " << tiempoMaxEspera << std::endl;
	std::cout << "Cantidad de clientes atendidos: " << cantClientesAtendidos << std::endl;
	std::cout << "Cantidad de clientes no atendidos: " << cantClientesNoAtendidos << std::endl;

	promedioEspera = tiempoMaxEspera / cantClientesAtendidos;
	if (cantClientesNoAtendidos != 0) {
promedioEsperaNoAtendidos = esperaTotal / cantClientesNoAtendidos;
	}
	

	
	std::cout << "Promedio de espera de clientes atendidos: " << promedioEspera << std::endl;
	std::cout << "Promedio de espera de clientes no atendidos: " << promedioEsperaNoAtendidos << std::endl;
	return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
