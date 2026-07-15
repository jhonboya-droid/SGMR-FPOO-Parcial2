#include "../include/Recurso.h"
#include <iostream>
using namespace std;

Recurso::Recurso(const string &identificador, const string &nombre) {
    this->identificador = identificador;
    this->nombre = nombre;
    this->disponible = true;
}

Recurso::~Recurso() {
    // Destructor virtual vacio: permite que las subclases liberen
    // correctamente sus propios recursos via la tabla de funciones virtuales.
}

void Recurso::mostrarInfo() const {
    cout << "[" << identificador << "] " << nombre
         << (disponible ? " (Disponible)" : " (Asignado)");
}

string Recurso::getIdentificador() const { return identificador; }
string Recurso::getNombre() const { return nombre; }
bool Recurso::isDisponible() const { return disponible; }
void Recurso::setDisponible(bool valor) { disponible = valor; }
