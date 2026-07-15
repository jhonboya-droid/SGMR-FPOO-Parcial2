#include "../include/Ambulancia.h"
#include <iostream>
using namespace std;

Ambulancia::Ambulancia(const string &placa, const string &modelo, double capacidadCarga)
    : Vehiculo(placa, modelo, capacidadCarga) {}

Ambulancia::~Ambulancia() {}

void Ambulancia::ejecutarAccion() const {
    cout << "Ambulancia " << identificador << ": Transportando paciente via terrestre" << endl;
}

void Ambulancia::mostrarInfo() const {
    cout << "[AMBULANCIA] ";
    Vehiculo::mostrarInfo();
    cout << endl;
}
