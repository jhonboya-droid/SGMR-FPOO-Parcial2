#include "../include/Rescatista.h"
#include <iostream>
using namespace std;

Rescatista::Rescatista(const string &codigo, const string &nombre, const string &especialidad)
    : Personal(codigo, nombre, especialidad) {}

Rescatista::~Rescatista() {}

void Rescatista::ejecutarAccion() const {
    cout << "Rescatista " << identificador << ": Buscando sobrevivientes en escombros" << endl;
}

void Rescatista::mostrarInfo() const {
    cout << "[RESCATISTA] ";
    Personal::mostrarInfo();
    cout << endl;
}
