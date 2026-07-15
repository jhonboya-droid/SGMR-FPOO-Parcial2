#ifndef AMBULANCIA_H
#define AMBULANCIA_H

#include "Vehiculo.h"

class Ambulancia : public Vehiculo {
public:
    Ambulancia(const string &placa, const string &modelo, double capacidadCarga);
    ~Ambulancia() override;

    void ejecutarAccion() const override;
    void mostrarInfo() const override;
};

#endif
