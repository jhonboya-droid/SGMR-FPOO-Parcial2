#ifndef PERSONAL_H
#define PERSONAL_H

#include "Recurso.h"

// Jerarquia intermedia: agrupa los recursos humanos (medicos, rescatistas).
class Personal : public Recurso {
protected:
    string especialidad;

public:
    Personal(const string &codigo, const string &nombre, const string &especialidad);
    virtual ~Personal();

    void mostrarInfo() const override;
    string getEspecialidad() const;
};

#endif
