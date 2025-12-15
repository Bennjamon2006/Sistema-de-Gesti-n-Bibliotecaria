#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <utils/entrada.h>
#include <estudiantes.h>
#include <libros.h>
#include <prestamos.h>

#define MAX_PRESTAMOS 2000

static Prestamo prestamos[MAX_PRESTAMOS];
static int cantidadPrestamos = 0;

static void mostrarPrestamosEstudiante(int rut);
static int validarFecha(const char *fecha);

void cargarPrestamosDesdeArchivo(const char *nombreArchivo)
{
  FILE *archivo = fopen(nombreArchivo, "r");

  if (archivo == NULL)
  {
    printf("Error al abrir el archivo '%s'\n", nombreArchivo);
    return;
  }

  cantidadPrestamos = 0;

  while (fscanf(archivo, "%d,%d,%13[^,],%10[^,],%10[^,],%d\n",
                &prestamos[cantidadPrestamos].idPrestamo,
                &prestamos[cantidadPrestamos].rutEstudiante,
                prestamos[cantidadPrestamos].isbnLibro,
                prestamos[cantidadPrestamos].fechaPrestamo,
                prestamos[cantidadPrestamos].fechaDevolucionEsperada,
                &prestamos[cantidadPrestamos].estado) == 6)
  {
    cantidadPrestamos++;

    if (cantidadPrestamos >= MAX_PRESTAMOS)
    {
      printf("Advertencia: Se alcanzo la capacidad maxima de prestamos (%d). Algunos prestamos pueden no haberse cargado.\n", MAX_PRESTAMOS);
      break;
    }
  }

  fclose(archivo);

  printf("Se cargaron %d prestamos desde el archivo '%s'\n", cantidadPrestamos, nombreArchivo);
}

void agregarPrestamo()
{
  if (cantidadPrestamos >= MAX_PRESTAMOS)
  {
    printf("Error: No se pueden agregar mas prestamos. Capacidad maxima alcanzada.\n");
    return;
  }

  Prestamo nuevoPrestamo;

  nuevoPrestamo.idPrestamo = (cantidadPrestamos == 0) ? 1 : prestamos[cantidadPrestamos - 1].idPrestamo + 1;

  do
  {
    nuevoPrestamo.rutEstudiante = ingresarEntero("Ingrese el RUT del estudiante: ");
    if (!existeEstudiante(nuevoPrestamo.rutEstudiante))
    {
      printf("Error: No existe un estudiante con RUT %d.\n", nuevoPrestamo.rutEstudiante);
    }
  } while (!existeEstudiante(nuevoPrestamo.rutEstudiante));

  char *isbn;
  int existe;

  do
  {
    printf("Ingrese el ISBN del libro: ");
    isbn = ingresarTexto();
    existe = existeLibro(isbn);
    if (!existe)
    {
      printf("Error: No existe un libro con ISBN %s.\n", isbn);
    }
  } while (!existe);

  strncpy(nuevoPrestamo.isbnLibro, isbn, sizeof(nuevoPrestamo.isbnLibro) - 1);
  nuevoPrestamo.isbnLibro[sizeof(nuevoPrestamo.isbnLibro) - 1] = '\0';
  free(isbn);

  if (!libroDisponible(nuevoPrestamo.isbnLibro))
  {
    printf("Error: El libro con ISBN %s no esta disponible para prestamo.\n", nuevoPrestamo.isbnLibro);
    return;
  }

  char *fechaPrestamo;
  do
  {
    printf("Ingrese la fecha de prestamo (DD/MM/AAAA): ");
    fechaPrestamo = ingresarTexto();

    if (!validarFecha(fechaPrestamo))
    {
      printf("Error: Fecha de prestamo invalida.\n");
      free(fechaPrestamo);
    }
  } while (!validarFecha(fechaPrestamo));

  strncpy(nuevoPrestamo.fechaPrestamo, fechaPrestamo, sizeof(nuevoPrestamo.fechaPrestamo) - 1);
  nuevoPrestamo.fechaPrestamo[sizeof(nuevoPrestamo.fechaPrestamo) - 1] = '\0';
  free(fechaPrestamo);

  char *fechaDevolucion;

  do
  {
    printf("Ingrese la fecha de devolucion esperada (DD/MM/AAAA): ");
    fechaDevolucion = ingresarTexto();

    if (!validarFecha(fechaDevolucion))
    {
      printf("Error: Fecha de devolucion esperada invalida.\n");
      free(fechaDevolucion);
    }
  } while (!validarFecha(fechaDevolucion));

  strncpy(nuevoPrestamo.fechaDevolucionEsperada, fechaDevolucion, sizeof(nuevoPrestamo.fechaDevolucionEsperada) - 1);
  nuevoPrestamo.fechaDevolucionEsperada[sizeof(nuevoPrestamo.fechaDevolucionEsperada) - 1] = '\0';
  free(fechaDevolucion);

  nuevoPrestamo.estado = 0; // Pendiente

  aumentarPrestadosLibro(nuevoPrestamo.isbnLibro);

  prestamos[cantidadPrestamos] = nuevoPrestamo;
  cantidadPrestamos++;
}

void guardarPrestamosEnArchivo(const char *nombreArchivo)
{
  FILE *archivo = fopen(nombreArchivo, "w");

  if (archivo == NULL)
  {
    printf("Error al abrir el archivo '%s' para escritura\n", nombreArchivo);
    return;
  }

  for (int i = 0; i < cantidadPrestamos; i++)
  {
    Prestamo pre = prestamos[i];
    fprintf(archivo, "%d,%d,%s,%s,%s,%d\n",
            pre.idPrestamo,
            pre.rutEstudiante,
            pre.isbnLibro,
            pre.fechaPrestamo,
            pre.fechaDevolucionEsperada,
            pre.estado);
  }

  fclose(archivo);

  printf("Se guardaron %d prestamos en el archivo '%s'\n", cantidadPrestamos, nombreArchivo);
}

void devolverPrestamo()
{
  int rut;

  do
  {
    rut = ingresarEntero("Ingrese el RUT del estudiante que devuelve el libro: ");
    if (!existeEstudiante(rut))
    {
      printf("Error: No existe un estudiante con RUT %d.\n", rut);
    }
  } while (!existeEstudiante(rut));

  if (prestamosEstudiantePendientes(rut) == 0)
  {
    printf("El estudiante con RUT %d no tiene prestamos pendientes.\n", rut);
    return;
  }

  mostrarPrestamosEstudiante(rut);

  int indicePrestamo;

  int opcion;

  do
  {
    opcion = ingresarEntero("Ingrese 1 si desea devolver un prestamo por ID, o 0 si desea devolver un prestamo por ISBN: ");

    if (opcion != 0 && opcion != 1)
    {
      printf("Opcion invalida. Intente de nuevo.\n");
      continue;
    }
  } while (opcion != 0 && opcion != 1);

  if (opcion == 1)
  {
    int idPrestamo = ingresarEntero("Ingrese el ID del prestamo a devolver: ");
    indicePrestamo = -1;

    for (int i = 0; i < cantidadPrestamos; i++)
    {
      if (prestamos[i].idPrestamo == idPrestamo && prestamos[i].rutEstudiante == rut && prestamos[i].estado == 0)
      {
        indicePrestamo = i;
        break;
      }
    }
  }
  else
  {
    printf("Ingrese el ISBN del libro a devolver: ");
    char *isbn = ingresarTexto();
    indicePrestamo = -1;

    for (int i = 0; i < cantidadPrestamos; i++)
    {
      if (strcmp(prestamos[i].isbnLibro, isbn) == 0 && prestamos[i].rutEstudiante == rut && prestamos[i].estado == 0)
      {
        indicePrestamo = i;
        break;
      }
    }

    free(isbn);
  }

  if (indicePrestamo == -1)
  {
    printf("Error: No se encontro un prestamo pendiente para el estudiante con RUT %d.\n", rut);
    return;
  }

  prestamos[indicePrestamo].estado = 1; // Devuelto
  disminuirPrestadosLibro(prestamos[indicePrestamo].isbnLibro);

  printf("Prestamo ID %d devuelto exitosamente.\n", prestamos[indicePrestamo].idPrestamo);
}

int prestamosEstudiantePendientes(int rut)
{
  int contador = 0;

  for (int i = 0; i < cantidadPrestamos; i++)
  {
    if (prestamos[i].rutEstudiante == rut && prestamos[i].estado == 0)
    {
      contador++;
    }
  }

  return contador;
}

static void mostrarPrestamosEstudiante(int rut)
{
  printf("Prestamos del estudiante con RUT %d:\n", rut);
  printf("ID Prestamo | ISBN Libro     | Fecha Prestamo | Fecha Devolucion Esperada | Estado\n");
  printf("-------------------------------------------------------------------------------\n");

  for (int i = 0; i < cantidadPrestamos; i++)
  {
    if (prestamos[i].rutEstudiante == rut && prestamos[i].estado == 0)
    {
      printf("%11d | %13s | %14s | %23s | %s\n",
             prestamos[i].idPrestamo,
             prestamos[i].isbnLibro,
             prestamos[i].fechaPrestamo,
             prestamos[i].fechaDevolucionEsperada,
             (prestamos[i].estado == 0) ? "Pendiente" : "Devuelto");
    }
  }
}

static int validarFecha(const char *fecha)
{
  int dia, mes, anio;

  if (sscanf(fecha, "%2d/%2d/%4d", &dia, &mes, &anio) != 3)
  {
    return 0;
  }

  if (anio < 1900 || anio > 2100 || mes < 1 || mes > 12 || dia < 1 || dia > 31)
  {
    return 0;
  }

  int diasEnMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

  if ((anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0))
  {
    diasEnMes[1] = 29; // Año bisiesto
  }

  if (dia > diasEnMes[mes - 1])
  {
    return 0;
  }

  return 1;
}