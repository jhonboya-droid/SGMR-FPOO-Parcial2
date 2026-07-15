#ifndef CONTROLADOR_H
#define CONTROLADOR_H

#include "Recurso.h"
#include "Mision.h"

// Clase Controladora (HU04): concentra toda la logica del sistema.
// main.cpp unicamente debe instanciar esta clase e invocar iniciar().
class Controlador {
private:
    Recurso **listaRecursos;   // arreglo dinamico de punteros (HT01)
    int cantidadRecursos;
    int capacidadRecursos;

    Mision **listaMisiones;    // arreglo dinamico de punteros (HT01)
    int cantidadMisiones;
    int capacidadMisiones;

    void redimensionarRecursos();
    void redimensionarMisiones();

    // Metodo oculto (HU05): precarga datos de prueba al iniciar el sistema.
    void cargarDatosPrueba();

    // Submenus / operaciones internas
    void verRecursos() const;
    void registrarRecurso();
    void crearMision();
    void asignarRecursoAMision();
    void ejecutarMision();

    int leerEntero(const string &mensaje) const;

public:
    Controlador(int capacidadInicialRecursos = 10, int capacidadInicialMisiones = 5);
    ~Controlador();

    // Unico punto de entrada invocado desde main.cpp (HU04).
    void iniciar();
};

#endif
