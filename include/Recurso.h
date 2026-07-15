#ifndef RECURSO_H
#define RECURSO_H

#include <string>
using namespace std;

// Clase base abstracta para todos los recursos del sistema (vehiculos y personal).
// Permite tratar de forma generica cualquier tipo de recurso (HU02) y define
// el contrato polimorfico que cada subclase debe implementar (HU03).
class Recurso {
protected:
    string identificador; // placa (vehiculos) o codigo (personal)
    string nombre;         // nombre del vehiculo/modelo o nombre de la persona
    bool disponible;

public:
    Recurso(const string &identificador, const string &nombre);
    virtual ~Recurso();

    // Metodo virtual puro: cada recurso concreto define su propia accion operativa.
    virtual void ejecutarAccion() const = 0;

    // Metodo virtual con implementacion base, puede ser extendido por subclases.
    virtual void mostrarInfo() const;

    string getIdentificador() const;
    string getNombre() const;
    bool isDisponible() const;
    void setDisponible(bool valor);
};

#endif
