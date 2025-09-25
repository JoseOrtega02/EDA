#include "Cola.h"
#include <iostream>

Cola::Cola(int max): datos(new int[max]), primero(-1), ultimo(-1), max(max),cantidad(0) {};

Cola::~Cola() {
	delete[] datos;
}

bool Cola::vacia() {
	return cantidad == 0;
}
bool Cola::llena() {
	return cantidad == max;
}
void Cola::insertar(int valor) {
	if (llena()) {
		std::cout << "Cola llena" << std::endl;
		return;
	}
	if (vacia()) {
		primero = 0;
		ultimo = 0;
	}
	
	datos[ultimo] = valor;
	ultimo = (ultimo + 1) % max;
	cantidad++;
	
	
}
int Cola::suprimir() {
	if (vacia()) {
		std::cout << "Cola vacia" << std::endl;
		return -1;
	}
	int elemento = datos[primero];
	primero = (primero + 1) % max;
	
	cantidad--;
	return elemento;
}

int Cola::getMax() {
	return max;
}
int Cola::getPrimero() {
	return primero;
}
int Cola::getUltimo() {
	return ultimo;
}
int Cola::getCantidad() {
	return cantidad;
}
void Cola::mostrar() {
	if (vacia()) {
		std::cout << "Cola vacia" << std::endl;
		return;
	}
	std::cout << "Cola: ";
	for (int i = 0; i < getCantidad(); i++) {
		std::cout << datos[(primero + i) % max] << " ";
	}
	std::cout << std::endl;
}