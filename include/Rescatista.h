#ifndef RESCATISTA_H
#define RESCATISTA_H

#include "Personal.h"

class Rescatista : public Personal {
public:
    Rescatista(const string &codigo, const string &nombre, const string &especialidad);
    ~Rescatista() override;

    void ejecutarAccion() const override;
    void mostrarInfo() const override;
};

#endif
