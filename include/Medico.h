#ifndef MEDICO_H
#define MEDICO_H

#include "Personal.h"

class Medico : public Personal {
public:
    Medico(const string &codigo, const string &nombre, const string &especialidad);
    ~Medico() override;

    void ejecutarAccion() const override;
    void mostrarInfo() const override;
};

#endif
