#include "../include/Vehiculo.h"
#include <iostream>
using namespace std;

Vehiculo::Vehiculo(const string &placa, const string &modelo, double capacidadCarga)
    : Recurso(placa, modelo) {
    this->capacidadCarga = capacidadCarga;
}

Vehiculo::~Vehiculo() {}

void Vehiculo::mostrarInfo() const {
    Recurso::mostrarInfo();
    cout << " | Capacidad: " << capacidadCarga;
}

double Vehiculo::getCapacidadCarga() const { return capacidadCarga; }
