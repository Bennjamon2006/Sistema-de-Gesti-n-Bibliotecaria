# Sistema de Gestión Bibliotecaria

Este proyecto corresponde a la **Tarea 2** de la asignatura de _Algoritmos y Programación_.
Consiste en el desarrollo de un **Sistema de Gestión Bibliotecaria** para la Universidad del Bío-Bío, orientado a reemplazar un sistema manual basado en registros en papel.

El sistema permite **administrar estudiantes, libros y préstamos**, validando la información ingresada, controlando el stock de libros y gestionando préstamos y devoluciones de manera consistente.

La solución está implementada en el lenguaje de programación **C**, utilizando **estructuras**, **arreglos estáticos**, **búsqueda binaria**, **ordenamiento**, y **manejo de archivos de texto** para la persistencia de los datos.

---

## Estructura del Proyecto

- `src/`
  Contiene los archivos fuente del proyecto (`.c`), organizados por módulos.
- `include/`
  Contiene los archivos de cabecera (`.h`) correspondientes a cada módulo.
- Archivos de texto utilizados para la carga y guardado de datos (`estudiantes.txt`, `libros.txt`, `prestamos.txt`).

---

## Características Clave

### Modularidad

El sistema está dividido en módulos independientes, cada uno responsable de una funcionalidad específica:

- **Estudiantes**: registro, búsqueda y listado de alumnos.
- **Libros**: gestión del inventario bibliográfico y control de stock.
- **Préstamos**: vinculación entre estudiantes y libros, control de préstamos activos y devoluciones.
- **Utilidades**: manejo de entrada segura por consola y funciones auxiliares.

Esta separación facilita la lectura, el mantenimiento y la reutilización del código.

---

### Validaciones y Consistencia de Datos

El programa implementa validaciones explícitas para:

- RUT de estudiantes (rango válido).
- ISBN de libros.
- Límites de longitud en campos de texto.
- Disponibilidad de stock antes de autorizar préstamos.
- Formato y validez de fechas.
- Control de duplicados en estudiantes y libros.

Esto garantiza la coherencia de la información tanto en memoria como en los archivos persistentes.

---

### Algoritmos Obligatorios

Se implementan y utilizan explícitamente los algoritmos solicitados en el enunciado:

- **Búsqueda binaria** para la búsqueda de estudiantes por RUT.
- **Ordenamiento** (burbuja) para mantener los datos ordenados y generar reportes.

---

### Manejo de Archivos

Al iniciar el programa, los datos se cargan automáticamente desde archivos de texto.
Al salir, toda la información se guarda nuevamente, reflejando los cambios realizados durante la ejecución.

Los archivos utilizan formatos normalizados, evitando duplicación de información innecesaria.

---

### Manejo de Memoria

El sistema utiliza memoria dinámica únicamente para la entrada de datos por consola, liberándola correctamente luego de su uso.
Los datos principales se almacenan en arreglos estáticos, evitando fugas de memoria y simplificando la gestión del estado del programa.

---

## Compilación y Ejecución

Desde el directorio raíz del proyecto, ejecutar:

```bash
gcc -o gestion_biblioteca src/*.c -Iinclude
```

Para ejecutar el programa:

```bash
./gestion_biblioteca
```

---

## Uso Básico

Al iniciar el programa, se presenta un menú principal con opciones como:

1. Gestión de estudiantes
2. Gestión de libros
3. Gestión de préstamos
4. Reportes
5. Salir del sistema

Cada módulo cuenta con su propio submenú, permitiendo realizar las operaciones solicitadas en el enunciado de la tarea.

---

## Dependencias

- **GCC** (GNU Compiler Collection)
- Sistema operativo compatible con ejecución de programas en consola (Linux o Windows)

---

## Licencia

Este proyecto fue desarrollado como **solución académica** y puede ser utilizado con fines educativos.

---

## Autor

**Benjamin Rivas Beltrán**
Estudiante de Ingeniería de Ejecución en Computación e Informática
Universidad del Bío-Bío
