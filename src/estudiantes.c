#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <utils/entrada.h>
#include <estudiantes.h>
#include <prestamos.h>

#define MIN_RUT 10000000
#define MAX_RUT 99999999
#define MIN_ANIO 1947
#define MAX_ANIO 2025
#define MAX_ESTUDIANTES 1000

static Estudiante estudiantes[MAX_ESTUDIANTES];
static int cantidadEstudiantes = 0;
static int ordenados = 0;

static Estudiante ingresarEstudiante();
static void ordenarEstudiantesPorRut();
static int obtenerIndicePorRut(int rut);

void cargarEstudiantesDesdeArchivo(const char *nombreArchivo)
{
  FILE *archivo = fopen(nombreArchivo, "r");

  if (archivo == NULL)
  {
    printf("Error al abrir el archivo '%s'\n", nombreArchivo);
    return;
  }

  cantidadEstudiantes = 0;

  while (fscanf(archivo, "%d,%50[^,],%50[^,],%d\n",
                &estudiantes[cantidadEstudiantes].rut,
                estudiantes[cantidadEstudiantes].nombre,
                estudiantes[cantidadEstudiantes].carrera,
                &estudiantes[cantidadEstudiantes].anioIngreso) == 4)
  {
    cantidadEstudiantes++;

    if (cantidadEstudiantes >= MAX_ESTUDIANTES)
    {
      printf("Advertencia: Se alcanzo la capacidad maxima de estudiantes (%d). Algunos estudiantes pueden no haberse cargado.\n", MAX_ESTUDIANTES);
      break;
    }
  }

  fclose(archivo);

  printf("Se cargaron %d estudiantes desde el archivo '%s'\n", cantidadEstudiantes, nombreArchivo);
}

void agregarEstudiante()
{
  if (cantidadEstudiantes >= MAX_ESTUDIANTES)
  {
    printf("Error: No se pueden agregar mas estudiantes. Capacidad maxima alcanzada.\n");
    return;
  }

  Estudiante nuevoEstudiante = ingresarEstudiante();

  if (obtenerIndicePorRut(nuevoEstudiante.rut) != -1)
  {
    printf("Error: Ya existe un estudiante con el RUT %d.\n", nuevoEstudiante.rut);
    return;
  }

  estudiantes[cantidadEstudiantes] = nuevoEstudiante;
  cantidadEstudiantes++;
  ordenados = 0;

  printf("Estudiante agregado exitosamente.\n");
}

void buscarEstudiante()
{
  if (cantidadEstudiantes == 0)
  {
    printf("No hay estudiantes registrados.\n");
    return;
  }

  int rutBuscado = ingresarEntero("Ingrese el RUT del estudiante a buscar (sin puntos ni digito verificador): ");
  int indice = obtenerIndicePorRut(rutBuscado);

  if (indice == -1)
  {
    printf("No se encontro un estudiante con el RUT %d.\n", rutBuscado);
    return;
  }

  Estudiante est = estudiantes[indice];
  printf("Estudiante encontrado:\n");
  printf("RUT: %d\n", est.rut);
  printf("Nombre: %s\n", est.nombre);
  printf("Carrera: %s\n", est.carrera);
  printf("Anio de Ingreso: %d\n", est.anioIngreso);
}

void listarEstudiantes()
{
  if (cantidadEstudiantes == 0)
  {
    printf("No hay estudiantes registrados.\n");
    return;
  }

  printf("|%-10s|%-50s|%-50s|%-12s|\n", "RUT", "Nombre", "Carrera", "Anio Ingreso");
  printf("---------------------------------------------------------------------------------------------------------------\n");
  for (int i = 0; i < cantidadEstudiantes; i++)
  {
    Estudiante est = estudiantes[i];
    printf("| %-9d|%-50s|%-50s|%-12d|\n", est.rut, est.nombre, est.carrera, est.anioIngreso);
  }
}

void guardarEstudiantesEnArchivo(const char *nombreArchivo)
{
  FILE *archivo = fopen(nombreArchivo, "w");

  if (archivo == NULL)
  {
    printf("Error al abrir el archivo '%s' para escritura\n", nombreArchivo);
    return;
  }

  for (int i = 0; i < cantidadEstudiantes; i++)
  {
    Estudiante est = estudiantes[i];
    fprintf(archivo, "%d,%s,%s,%d\n", est.rut, est.nombre, est.carrera, est.anioIngreso);
  }

  fclose(archivo);

  printf("Se guardaron %d estudiantes en el archivo '%s'\n", cantidadEstudiantes, nombreArchivo);
}

int existeEstudiante(int rut)
{
  return obtenerIndicePorRut(rut) != -1;
}

void reportarEstudiantesPrestamistas()
{
  printf("Estudiantes con prestamos pendientes:\n");
  printf("|%-10s|%-50s|%-50s|%-12s|%-20s|\n", "RUT", "Nombre", "Carrera", "Anio Ingreso", "Prestamos Pendientes");
  printf("------------------------------------------------------------------------------------------------------------------------\n");

  for (int i = 0; i < cantidadEstudiantes; i++)
  {
    int pendientes = prestamosEstudiantePendientes(estudiantes[i].rut);
    if (pendientes > 0)
    {
      Estudiante est = estudiantes[i];
      printf("| %-9d|%-50s|%-50s|%-12d|%-20d|\n", est.rut, est.nombre, est.carrera, est.anioIngreso, pendientes);
    }
  }
}

// Funciones privadas

static Estudiante ingresarEstudiante()
{
  Estudiante nuevoEstudiante;

  char *buffer;
  int largo, limite = sizeof(nuevoEstudiante.nombre) - 1;

  do
  {
    printf("Ingrese nombre del estudiante: ");
    buffer = ingresarTexto();

    largo = strlen(buffer);

    if (largo > limite)
    {
      printf("Error: El nombre del estudiante no puede exceder los %d caracteres.\n", limite);
      free(buffer);
    }

  } while (largo > limite);
  nuevoEstudiante.nombre[0] = '\0';
  strncpy(nuevoEstudiante.nombre, buffer, largo);
  nuevoEstudiante.nombre[largo] = '\0';
  free(buffer);

  do
  {
    nuevoEstudiante.rut = ingresarEntero("Ingrese RUT del esudiante sin puntos ni digito verificador (ej: 12345678): ");

    if (nuevoEstudiante.rut < MIN_RUT || nuevoEstudiante.rut > MAX_RUT)
    {
      printf("Error: RUT fuera de rango [%d - %d]\n", MIN_RUT, MAX_RUT);
    }
  } while (nuevoEstudiante.rut < MIN_RUT || nuevoEstudiante.rut > MAX_RUT);

  limite = sizeof(nuevoEstudiante.carrera) - 1;

  do
  {
    printf("Ingrese la carrera del estudiante: ");
    buffer = ingresarTexto();

    largo = strlen(buffer);

    if (largo > limite)
    {
      printf("Error: La carrera del estudiante no puede exceder los %d caracteres.\n", limite);
      free(buffer);
    }

  } while (largo > limite);

  nuevoEstudiante.carrera[0] = '\0';
  strncpy(nuevoEstudiante.carrera, buffer, largo);
  nuevoEstudiante.carrera[largo] = '\0';
  free(buffer);

  do
  {
    nuevoEstudiante.anioIngreso = ingresarEntero("Ingrese el anio de ingreso del estudiante (ej: 2020): ");

    if (nuevoEstudiante.anioIngreso < MIN_ANIO || nuevoEstudiante.anioIngreso > MAX_ANIO)
    {
      printf("Error: Anio de ingreso fuera de rango [%d - %d]\n", MIN_ANIO, MAX_ANIO);
    }
  } while (nuevoEstudiante.anioIngreso < MIN_ANIO || nuevoEstudiante.anioIngreso > MAX_ANIO);

  return nuevoEstudiante;
}

static void ordenarEstudiantesPorRut()
{
  for (int i = 0; i < cantidadEstudiantes - 1; i++)
  {
    for (int j = 0; j < cantidadEstudiantes - i - 1; j++)
    {
      if (estudiantes[j].rut > estudiantes[j + 1].rut)
      {
        Estudiante temp = estudiantes[j];
        estudiantes[j] = estudiantes[j + 1];
        estudiantes[j + 1] = temp;
      }
    }
  }

  ordenados = 1;
}

static int obtenerIndicePorRut(int rut)
{
  if (!ordenados)
  {
    ordenarEstudiantesPorRut();
  }

  int inicio = 0, fin = cantidadEstudiantes - 1, medio;

  while (inicio <= fin)
  {
    medio = (inicio + fin) / 2;

    if (estudiantes[medio].rut == rut)
    {
      return medio;
    }
    else if (estudiantes[medio].rut < rut)
    {
      inicio = medio + 1;
    }
    else
    {
      fin = medio - 1;
    }
  }

  return -1;
}