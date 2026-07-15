#include "../include/Medico.h"
#include <iostream>
using namespace std;

Medico::Medico(const string &codigo, const string &nombre, const string &especialidad)
    : Personal(codigo, nombre, especialidad) {}

Medico::~Medico() {}

void Medico::ejecutarAccion() const {
    cout << "Medico " << identificador << ": Estabilizando signos vitales" << endl;
}

void Medico::mostrarInfo() const {
    cout << "[MEDICO] ";
    Personal::mostrarInfo();
    cout << endl;
}
