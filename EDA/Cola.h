#pragma once
#ifndef COLA_H
#define COLA_H

class Cola {
	int* datos;
	int primero;
	int ultimo;
	int max;
	int cantidad;

public:
	Cola(int max);
	~Cola();
	bool vacia();
	bool llena();
	void insertar(int valor);
	int suprimir();
	int getMax();
	int getPrimero();
	int getUltimo();
	int getCantidad();
	void mostrar();
};

#endif