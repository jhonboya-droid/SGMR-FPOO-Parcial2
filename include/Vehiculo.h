#ifndef VEHICULO_H
#define VEHICULO_H

#include "Recurso.h"

// Jerarquia intermedia: agrupa los recursos de tipo vehicular (terrestres/aereos).
class Vehiculo : public Recurso {
protected:
    double capacidadCarga; // kg o numero de personas, segun el tipo

public:
    Vehiculo(const string &placa, const string &modelo, double capacidadCarga);
    virtual ~Vehiculo();

    void mostrarInfo() const override;
    double getCapacidadCarga() const;
};

#endif
