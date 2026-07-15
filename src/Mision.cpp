#include "../include/Mision.h"
#include <iostream>
using namespace std;

Mision::Mision(const string &nombreMision, const string &zona, int capacidadInicial) {
    this->nombreMision = nombreMision;
    this->zona = zona;
    this->capacidadMax = (capacidadInicial > 0) ? capacidadInicial : 5;
    this->cantidadRecursos = 0;
    this->recursosAsignados = new Recurso*[capacidadMax];
    for (int i = 0; i < capacidadMax; i++) {
        recursosAsignados[i] = nullptr;
    }
}

Mision::~Mision() {
    // Solo se libera el arreglo de punteros. Los objetos Recurso son
    // propiedad del inventario general del Controlador y se liberan alli.
    delete[] recursosAsignados;
    recursosAsignados = nullptr;
}

void Mision::redimensionar() {
    int nuevaCapacidad = capacidadMax * 2;
    Recurso **nuevoArreglo = new Recurso*[nuevaCapacidad];
    for (int i = 0; i < cantidadRecursos; i++) {
        nuevoArreglo[i] = recursosAsignados[i];
    }
    for (int i = cantidadRecursos; i < nuevaCapacidad; i++) {
        nuevoArreglo[i] = nullptr;
    }
    delete[] recursosAsignados;
    recursosAsignados = nuevoArreglo;
    capacidadMax = nuevaCapacidad;
}

bool Mision::asignarRecurso(Recurso *recurso) {
    if (recurso == nullptr || !recurso->isDisponible()) {
        return false;
    }
    if (cantidadRecursos >= capacidadMax) {
        redimensionar();
    }
    recursosAsignados[cantidadRecursos] = recurso;
    cantidadRecursos++;
    recurso->setDisponible(false);
    return true;
}

void Mision::ejecutarMision() const {
    cout << "\n=== Ejecutando mision: " << nombreMision << " (Zona: " << zona << ") ===" << endl;
    if (cantidadRecursos == 0) {
        cout << "No hay recursos asignados a esta mision." << endl;
        return;
    }
    for (int i = 0; i < cantidadRecursos; i++) {
        // Llamada polimorfica: cada subclase concreta imprime su propia accion (HU03).
        recursosAsignados[i]->ejecutarAccion();
    }
}

void Mision::mostrarInfo() const {
    cout << "Mision: " << nombreMision << " | Zona: " << zona
         << " | Recursos asignados: " << cantidadRecursos << endl;
    for (int i = 0; i < cantidadRecursos; i++) {
        cout << "   - ";
        recursosAsignados[i]->mostrarInfo();
    }
}

string Mision::getNombreMision() const { return nombreMision; }
int Mision::getCantidadRecursos() const { return cantidadRecursos; }
