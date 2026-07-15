#include "../include/Personal.h"
#include <iostream>
using namespace std;

Personal::Personal(const string &codigo, const string &nombre, const string &especialidad)
    : Recurso(codigo, nombre) {
    this->especialidad = especialidad;
}

Personal::~Personal() {}

void Personal::mostrarInfo() const {
    Recurso::mostrarInfo();
    cout << " | Especialidad: " << especialidad;
}

string Personal::getEspecialidad() const { return especialidad; }
