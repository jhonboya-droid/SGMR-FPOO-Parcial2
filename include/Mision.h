#ifndef MISION_H
#define MISION_H

#include <string>
#include "Recurso.h"
using namespace std;

// Representa una mision de emergencia. Almacena los recursos asignados
// (HU02) mediante un arreglo dinamico de punteros a la clase base Recurso,
// cumpliendo HT01 (prohibido std::vector) sin ser dueña de esos objetos:
// los recursos siguen perteneciendo al inventario general del Controlador,
// por lo que el destructor de Mision solo libera el arreglo de punteros,
// nunca los objetos Recurso apuntados (evita doble delete / dangling).
class Mision {
private:
    string nombreMision;
    string zona;
    Recurso **recursosAsignados; // arreglo dinamico de punteros (HT01)
    int cantidadRecursos;
    int capacidadMax;

    void redimensionar();

public:
    Mision(const string &nombreMision, const string &zona, int capacidadInicial = 5);
    ~Mision();

    // Paso de recurso por puntero (HT03): no se clona el objeto.
    bool asignarRecurso(Recurso *recurso);

    // Recorre los recursos asignados invocando su comportamiento polimorfico (HU03).
    void ejecutarMision() const;

    void mostrarInfo() const;

    string getNombreMision() const;
    int getCantidadRecursos() const;
};

#endif
