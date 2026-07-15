# SGMR - Sistema de Gestión de Misiones de Rescate

Parcial 2 - Fundamentos de Programación Orientada a Objetos (Grupo 80)

## Estructura del proyecto

```
SGMR/
├── include/          # Archivos .h (declaraciones de clases)
│   ├── Recurso.h        # Clase base abstracta
│   ├── Vehiculo.h        # Hereda de Recurso
│   ├── Ambulancia.h       # Hereda de Vehiculo
│   ├── Helicoptero.h      # Hereda de Vehiculo
│   ├── Personal.h        # Hereda de Recurso
│   ├── Medico.h           # Hereda de Personal
│   ├── Rescatista.h       # Hereda de Personal
│   ├── Mision.h          # Contiene Recurso** (agregación)
│   └── Controlador.h     # Clase controladora / menú
├── src/               # Archivos .cpp (implementaciones)
│   └── main.cpp          # Solo instancia Controlador e invoca iniciar()
├── diagrama.dot           # Fuente Graphviz del diagrama de clases
├── diagrama_uml.svg       # Diagrama UML (vectorial)
└── diagrama_uml.png       # Diagrama UML (imagen)
```

## Cómo compilar

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -o sgmr
./sgmr
```

## Decisiones de diseño (mapeo con requerimientos)

- **Jerarquía de clases (HU01, HU02, Rúbrica ítem 2):**
  `Recurso` es una clase abstracta con el método virtual puro `ejecutarAccion()`.
  Se especializa en dos ramas: `Vehiculo` (→ `Ambulancia`, `Helicoptero`) y
  `Personal` (→ `Medico`, `Rescatista`). Esto permite tratar cualquier recurso
  bajo el tipo genérico `Recurso*` sin perder sus propiedades específicas.

- **Polimorfismo (HU03):** `Mision::ejecutarMision()` recorre su arreglo de
  `Recurso*` invocando `ejecutarAccion()`, que es virtual y se resuelve en
  tiempo de ejecución según el tipo real del objeto (ambulancia, helicóptero,
  médico o rescatista), produciendo la salida diferenciada pedida en el enunciado.

- **Memoria dinámica manual (HT01):** Tanto `Controlador` como `Mision` usan
  arreglos dinámicos de punteros (`Recurso**`, `Mision**`), instanciados con
  `new` y redimensionados manualmente al duplicar su capacidad cuando se
  llenan. No se usa `std::vector` en ningún punto del motor lógico.

- **Propiedad de los objetos y liberación de memoria (HT02):** El inventario
  general (`Controlador::listaRecursos`) es el único dueño de los objetos
  `Recurso`. `Mision` solo guarda punteros a esos mismos objetos (asociación,
  no composición), por lo que su destructor libera únicamente el arreglo de
  punteros (`delete[]`) y nunca los objetos apuntados, evitando doble
  liberación (`double free`). El destructor de `Controlador` sí libera cada
  `Recurso*` y cada `Mision*` individualmente (`delete`) y luego el arreglo
  contenedor (`delete[]`).

- **Paso de mensajes eficiente (HT03):** Todos los métodos que reciben
  objetos complejos los reciben por puntero (`Recurso *recurso`) o por
  referencia constante (`const string &nombre`), evitando copias en el Stack.

- **Clase Controladora y menú (HU04):** `main.cpp` únicamente crea un
  `Controlador` e invoca `iniciar()`. Toda la lógica de navegación y
  delegación vive en `Controlador`.

- **Datos quemados (HU05):** `Controlador::cargarDatosPrueba()` (privado,
  invocado automáticamente desde `iniciar()`) precarga 2 ambulancias, 1
  helicóptero, 2 médicos, 2 rescatistas y 2 misiones.

## Pendiente antes de entregar

1. Subir este código a un repositorio de GitHub (público o con acceso al
   profesor) haciendo commits incrementales entre los dos integrantes.
2. Incluir en el PDF de entrega: nombres y códigos de ambos integrantes,
   el enlace al repositorio, y el enlace o imagen del diagrama de clases
   (`diagrama_uml.png` / `diagrama_uml.svg` incluidos aquí).
