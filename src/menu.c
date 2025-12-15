#include <stdio.h>
#include <menu.h>
#include <utils/entrada.h>
#include <utils/ui.h>
#include <estudiantes.h>
#include <libros.h>
#include <prestamos.h>

static void menuEstudiantes();
static void menuLibros();
static void menuPrestamos();
static void menuReportes();

void menuPrincipal()
{
  cargarEstudiantesDesdeArchivo("estudiantes.txt");
  cargarLibrosDesdeArchivo("libros.txt");
  cargarPrestamosDesdeArchivo("prestamos.txt");

  char *menu[] = {
      "GESTION BIBLIOTECA",
      "Administrar Estudiantes",
      "Administrar libros",
      "Administrar prestamos",
      "Generar reportes",
      NULL};
  int opcion;

  do
  {
    mostrarMenu(menu);
    opcion = ingresarEntero("Ingrese una opcion: ");

    switch (opcion)
    {
    case 1:
      menuEstudiantes();
      break;
    case 2:
      menuLibros();
      break;
    case 3:
      menuPrestamos();
      break;
    case 4:
      menuReportes();
      break;
    case 0:
      printf("Saliendo del programa.\n");
      break;
    default:
      printf("Opcion invalida.\n");
      break;
    }

    esperarTecla();
    limpiarPantalla();
  } while (opcion != 0);

  printf("Guardando datos antes de salir...\n");
  guardarEstudiantesEnArchivo("estudiantes.txt");
  guardarLibrosEnArchivo("libros.txt");
  guardarPrestamosEnArchivo("prestamos.txt");
}

static void menuEstudiantes()
{
  char *menu[] = {
      "GESTION DE ESTUDIANTES",
      "Agregar estudiante",
      "Buscar estudiante por ID",
      "Listar estudiantes",
      NULL};
  int opcion;

  do
  {
    mostrarMenu(menu);
    opcion = ingresarEntero("Ingrese una opcion: ");

    switch (opcion)
    {
    case 1:
      agregarEstudiante();
      break;
    case 2:
      buscarEstudiante();
      break;
    case 3:
      listarEstudiantes();
      break;
    case 0:
      printf("Volviendo al menu principal.\n");
      return;
    default:
      printf("Opcion invalida.\n");
      break;
    }

    esperarTecla();
  } while (opcion != 0);
}

static void menuLibros()
{
  char *menu[] = {
      "GESTION DE LIBROS",
      "Agregar libro",
      "Buscar libro por ISBN",
      "Aumentar stock de libro",
      NULL};
  int opcion;

  do
  {
    mostrarMenu(menu);
    opcion = ingresarEntero("Ingrese una opcion: ");

    switch (opcion)
    {
    case 1:
      agregarLibro();
      break;
    case 2:
      buscarLibroPorISBN();
      break;
    case 3:
      aumentarStockLibro();
      break;
    case 0:
      printf("Volviendo al menu principal.\n");
      return;
    default:
      printf("Opcion invalida.\n");
      break;
    }

    esperarTecla();
  } while (opcion != 0);
}

static void menuPrestamos()
{
  char *menu[] = {
      "GESTION DE PRESTAMOS",
      "Agregar prestamo",
      "Devolver prestamo",
      NULL};
  int opcion;

  do
  {
    mostrarMenu(menu);
    opcion = ingresarEntero("Ingrese una opcion: ");

    switch (opcion)
    {
    case 1:
      agregarPrestamo();
      break;
    case 2:
      devolverPrestamo();
      break;
    case 0:
      printf("Volviendo al menu principal.\n");
      return;
    default:
      printf("Opcion invalida.\n");
      break;
    }

    esperarTecla();
  } while (opcion != 0);
}

static void menuReportes()
{
  char *menu[] = {
      "REPORTES",
      "Estudiantes con prestamos pendientes",
      "Libros por categoria",
      NULL};
  int opcion;

  do
  {
    mostrarMenu(menu);
    opcion = ingresarEntero("Ingrese una opcion: ");

    switch (opcion)
    {
    case 1:
      reportarEstudiantesPrestamistas();
      break;
    case 2:
      reportarLibrosPorCategoria();
      break;
    case 0:
      printf("Volviendo al menu principal.\n");
      return;
    default:
      printf("Opcion invalida.\n");
      break;
    }

    esperarTecla();
  } while (opcion != 0);
}