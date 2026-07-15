#ifndef HELICOPTERO_H
#define HELICOPTERO_H

#include "Vehiculo.h"

class Helicoptero : public Vehiculo {
public:
    Helicoptero(const string &placa, const string &modelo, double capacidadCarga);
    ~Helicoptero() override;

    void ejecutarAccion() const override;
    void mostrarInfo() const override;
};

#endif
