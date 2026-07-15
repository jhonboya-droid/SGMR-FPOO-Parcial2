#include "../include/Helicoptero.h"
#include <iostream>
using namespace std;

Helicoptero::Helicoptero(const string &placa, const string &modelo, double capacidadCarga)
    : Vehiculo(placa, modelo, capacidadCarga) {}

Helicoptero::~Helicoptero() {}

void Helicoptero::ejecutarAccion() const {
    cout << "Helicoptero " << identificador << ": Realizando extraccion aerea" << endl;
}

void Helicoptero::mostrarInfo() const {
    cout << "[HELICOPTERO] ";
    Vehiculo::mostrarInfo();
    cout << endl;
}
