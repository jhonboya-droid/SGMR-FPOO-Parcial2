#include "../include/Controlador.h"
#include "../include/Ambulancia.h"
#include "../include/Helicoptero.h"
#include "../include/Medico.h"
#include "../include/Rescatista.h"
#include <iostream>
#include <limits>
using namespace std;

Controlador::Controlador(int capacidadInicialRecursos, int capacidadInicialMisiones) {
    capacidadRecursos = (capacidadInicialRecursos > 0) ? capacidadInicialRecursos : 10;
    capacidadMisiones = (capacidadInicialMisiones > 0) ? capacidadInicialMisiones : 5;
    cantidadRecursos = 0;
    cantidadMisiones = 0;

    listaRecursos = new Recurso*[capacidadRecursos];
    for (int i = 0; i < capacidadRecursos; i++) listaRecursos[i] = nullptr;

    listaMisiones = new Mision*[capacidadMisiones];
    for (int i = 0; i < capacidadMisiones; i++) listaMisiones[i] = nullptr;
}

Controlador::~Controlador() {
    // HT02: liberacion completa de toda la memoria dinamica del sistema.
    for (int i = 0; i < cantidadRecursos; i++) {
        delete listaRecursos[i];
        listaRecursos[i] = nullptr;
    }
    delete[] listaRecursos;

    for (int i = 0; i < cantidadMisiones; i++) {
        delete listaMisiones[i];
        listaMisiones[i] = nullptr;
    }
    delete[] listaMisiones;

    cout << "\nMemoria liberada correctamente. Cerrando SGMR..." << endl;
}

void Controlador::redimensionarRecursos() {
    int nuevaCapacidad = capacidadRecursos * 2;
    Recurso **nuevoArreglo = new Recurso*[nuevaCapacidad];
    for (int i = 0; i < cantidadRecursos; i++) nuevoArreglo[i] = listaRecursos[i];
    for (int i = cantidadRecursos; i < nuevaCapacidad; i++) nuevoArreglo[i] = nullptr;
    delete[] listaRecursos;
    listaRecursos = nuevoArreglo;
    capacidadRecursos = nuevaCapacidad;
}

void Controlador::redimensionarMisiones() {
    int nuevaCapacidad = capacidadMisiones * 2;
    Mision **nuevoArreglo = new Mision*[nuevaCapacidad];
    for (int i = 0; i < cantidadMisiones; i++) nuevoArreglo[i] = listaMisiones[i];
    for (int i = cantidadMisiones; i < nuevaCapacidad; i++) nuevoArreglo[i] = nullptr;
    delete[] listaMisiones;
    listaMisiones = nuevoArreglo;
    capacidadMisiones = nuevaCapacidad;
}

void Controlador::cargarDatosPrueba() {
    // HU05: datos quemados para pruebas inmediatas de asignacion y ejecucion.
    listaRecursos[cantidadRecursos++] = new Ambulancia("AMB-001", "Ambulancia Cruz Roja 1", 2);
    listaRecursos[cantidadRecursos++] = new Ambulancia("AMB-002", "Ambulancia Cruz Roja 2", 2);
    listaRecursos[cantidadRecursos++] = new Helicoptero("HEL-001", "Helicoptero UH-1H", 4);
    listaRecursos[cantidadRecursos++] = new Medico("MED-001", "Dra. Ana Torres", "Medicina de Urgencias");
    listaRecursos[cantidadRecursos++] = new Medico("MED-002", "Dr. Luis Ramirez", "Trauma");
    listaRecursos[cantidadRecursos++] = new Rescatista("RES-001", "Carlos Gomez", "Rescate en Estructuras Colapsadas");
    listaRecursos[cantidadRecursos++] = new Rescatista("RES-002", "Maria Lopez", "Busqueda y Rescate Acuatico");

    listaMisiones[cantidadMisiones++] = new Mision("Deslizamiento Ladera Norte", "Ladera Norte - Cali");
    listaMisiones[cantidadMisiones++] = new Mision("Inundacion Rio Cauca", "Corregimiento Navarro");

    cout << "Datos de prueba cargados: " << cantidadRecursos << " recursos y "
         << cantidadMisiones << " misiones." << endl;
}

int Controlador::leerEntero(const string &mensaje) const {
    int valor;
    cout << mensaje;
    while (!(cin >> valor)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada invalida. Intente de nuevo: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return valor;
}

void Controlador::verRecursos() const {
    cout << "\n--- Inventario de Recursos (" << cantidadRecursos << ") ---" << endl;
    if (cantidadRecursos == 0) {
        cout << "No hay recursos registrados." << endl;
        return;
    }
    for (int i = 0; i < cantidadRecursos; i++) {
        cout << i << ". ";
        listaRecursos[i]->mostrarInfo();
    }

    cout << "\n--- Misiones (" << cantidadMisiones << ") ---" << endl;
    if (cantidadMisiones == 0) {
        cout << "No hay misiones registradas." << endl;
        return;
    }
    for (int i = 0; i < cantidadMisiones; i++) {
        cout << i << ". ";
        listaMisiones[i]->mostrarInfo();
    }
}

void Controlador::registrarRecurso() {
    if (cantidadRecursos >= capacidadRecursos) {
        redimensionarRecursos();
    }

    cout << "\nTipo de recurso a registrar:\n"
         << "1. Ambulancia\n2. Helicoptero\n3. Medico\n4. Rescatista\n";
    int tipo = leerEntero("Seleccione una opcion: ");

    string idOCodigo, nombre, extra;
    Recurso *nuevo = nullptr;

    switch (tipo) {
        case 1: {
            cout << "Placa: "; getline(cin, idOCodigo);
            cout << "Modelo: "; getline(cin, nombre);
            double capacidad = leerEntero("Capacidad (num. pacientes): ");
            nuevo = new Ambulancia(idOCodigo, nombre, capacidad);
            break;
        }
        case 2: {
            cout << "Placa: "; getline(cin, idOCodigo);
            cout << "Modelo: "; getline(cin, nombre);
            double capacidad = leerEntero("Capacidad (num. pasajeros): ");
            nuevo = new Helicoptero(idOCodigo, nombre, capacidad);
            break;
        }
        case 3: {
            cout << "Codigo: "; getline(cin, idOCodigo);
            cout << "Nombre: "; getline(cin, nombre);
            cout << "Especialidad: "; getline(cin, extra);
            nuevo = new Medico(idOCodigo, nombre, extra);
            break;
        }
        case 4: {
            cout << "Codigo: "; getline(cin, idOCodigo);
            cout << "Nombre: "; getline(cin, nombre);
            cout << "Especialidad: "; getline(cin, extra);
            nuevo = new Rescatista(idOCodigo, nombre, extra);
            break;
        }
        default:
            cout << "Opcion invalida." << endl;
            return;
    }

    listaRecursos[cantidadRecursos++] = nuevo;
    cout << "Recurso registrado correctamente." << endl;
}

void Controlador::crearMision() {
    if (cantidadMisiones >= capacidadMisiones) {
        redimensionarMisiones();
    }
    string nombreMision, zona;
    cout << "\nNombre de la mision: "; getline(cin, nombreMision);
    cout << "Zona de emergencia: "; getline(cin, zona);

    listaMisiones[cantidadMisiones++] = new Mision(nombreMision, zona);
    cout << "Mision creada correctamente." << endl;
}

void Controlador::asignarRecursoAMision() {
    if (cantidadMisiones == 0) {
        cout << "Primero debe crear una mision." << endl;
        return;
    }
    if (cantidadRecursos == 0) {
        cout << "No hay recursos registrados en el inventario." << endl;
        return;
    }

    verRecursos();
    int idxMision = leerEntero("\nIndice de la mision destino: ");
    if (idxMision < 0 || idxMision >= cantidadMisiones) {
        cout << "Indice de mision invalido." << endl;
        return;
    }

    int idxRecurso = leerEntero("Indice del recurso a asignar: ");
    if (idxRecurso < 0 || idxRecurso >= cantidadRecursos) {
        cout << "Indice de recurso invalido." << endl;
        return;
    }

    // Paso por puntero (HT03): la mision guarda la misma direccion, no una copia.
    bool asignado = listaMisiones[idxMision]->asignarRecurso(listaRecursos[idxRecurso]);
    if (asignado) {
        cout << "Recurso asignado exitosamente a la mision." << endl;
    } else {
        cout << "El recurso no esta disponible o ya fue asignado." << endl;
    }
}

void Controlador::ejecutarMision() {
    if (cantidadMisiones == 0) {
        cout << "No hay misiones registradas." << endl;
        return;
    }
    for (int i = 0; i < cantidadMisiones; i++) {
        cout << i << ". " << listaMisiones[i]->getNombreMision() << endl;
    }
    int idx = leerEntero("Indice de la mision a ejecutar: ");
    if (idx < 0 || idx >= cantidadMisiones) {
        cout << "Indice invalido." << endl;
        return;
    }
    // Delegacion polimorfica (HU03): Mision recorre sus recursos e invoca ejecutarAccion().
    listaMisiones[idx]->ejecutarMision();
}

void Controlador::iniciar() {
    cout << "==========================================" << endl;
    cout << " Sistema de Gestion de Misiones de Rescate " << endl;
    cout << "==========================================" << endl;

    cargarDatosPrueba();

    int opcion = -1;
    do {
        cout << "\n----- MENU PRINCIPAL -----\n"
             << "1. Ver recursos\n"
             << "2. Registrar recurso\n"
             << "3. Crear Mision\n"
             << "4. Asignar recurso a mision\n"
             << "5. Ejecutar mision\n"
             << "6. Salir\n";
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1: verRecursos(); break;
            case 2: registrarRecurso(); break;
            case 3: crearMision(); break;
            case 4: asignarRecursoAMision(); break;
            case 5: ejecutarMision(); break;
            case 6: cout << "Saliendo del sistema..." << endl; break;
            default: cout << "Opcion no valida, intente de nuevo." << endl;
        }
    } while (opcion != 6);
}
