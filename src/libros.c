#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <utils/entrada.h>
#include <libros.h>

#define MAX_LIBROS 1000

static Libro libros[MAX_LIBROS];
static int cantidadLibros = 0;
int ordenados = 0;

static int validarISBN(const char *isbn);
static Libro ingresarLibro();
static void ordenarLibrosPorISBN();
static int obtenerIndicePorISBN(const char *isbn);
static void ordenarLibrosPorCategoria();

void cargarLibrosDesdeArchivo(const char *nombreArchivo)
{
  FILE *archivo = fopen(nombreArchivo, "r");

  if (archivo == NULL)
  {
    printf("Error al abrir el archivo '%s'\n", nombreArchivo);
    return;
  }

  cantidadLibros = 0;

  while (fscanf(archivo, "%13[^,],%100[^,],%50[^,],%30[^,],%d,%d\n",
                libros[cantidadLibros].isbn,
                libros[cantidadLibros].titulo,
                libros[cantidadLibros].autor,
                libros[cantidadLibros].categoria,
                &libros[cantidadLibros].stockTotal,
                &libros[cantidadLibros].prestados) == 6)
  {
    if (validarISBN(libros[cantidadLibros].isbn))
    {
      cantidadLibros++;
      if (cantidadLibros >= MAX_LIBROS)
      {
        printf("Advertencia: Se alcanzo la capacidad maxima de libros (%d). Algunos libros pueden no haberse cargado.\n", MAX_LIBROS);
        break;
      }
    }
    else
    {
      printf("Advertencia: ISBN invalido '%s' en el archivo '%s'. Libro no cargado.\n", libros[cantidadLibros].isbn, nombreArchivo);
    }
  }

  fclose(archivo);

  printf("Se cargaron %d libros desde el archivo '%s'\n", cantidadLibros, nombreArchivo);

  ordenados = 0;
}

void agregarLibro()
{
  if (cantidadLibros >= MAX_LIBROS)
  {
    printf("Error: No se pueden agregar mas libros. Capacidad maxima alcanzada.\n");
    return;
  }

  Libro nuevoLibro = ingresarLibro();

  if (obtenerIndicePorISBN(nuevoLibro.isbn) != -1)
  {
    printf("Error: Ya existe un libro con el ISBN %s.\n", nuevoLibro.isbn);
    return;
  }

  libros[cantidadLibros] = nuevoLibro;
  cantidadLibros++;

  ordenados = 0;
}

void buscarLibroPorISBN()
{
  if (cantidadLibros == 0)
  {
    printf("No hay libros registrados.\n");
    return;
  }

  char isbnBuscado[14];
  printf("Ingrese el ISBN del libro a buscar: ");
  char *buffer = ingresarTexto();
  strncpy(isbnBuscado, buffer, 13);
  isbnBuscado[13] = '\0';
  free(buffer);

  int indice = obtenerIndicePorISBN(isbnBuscado);

  if (indice == -1)
  {
    printf("No se encontro un libro con el ISBN %s.\n", isbnBuscado);
    return;
  }

  Libro libro = libros[indice];
  printf("Libro encontrado:\n");
  printf("ISBN: %s\n", libro.isbn);
  printf("Titulo: %s\n", libro.titulo);
  printf("Autor: %s\n", libro.autor);
  printf("Categoria: %s\n", libro.categoria);
  printf("Stock Total: %d\n", libro.stockTotal);
  printf("Prestados: %d\n", libro.prestados);
  printf("Disponibles: %d\n", libro.stockTotal - libro.prestados);
}

void aumentarStockLibro()
{
  if (cantidadLibros == 0)
  {
    printf("No hay libros registrados.\n");
    return;
  }

  char isbn[14];
  printf("Ingrese el ISBN del libro al que desea aumentar el stock: ");

  char *buffer = ingresarTexto();
  strncpy(isbn, buffer, 13);
  isbn[13] = '\0';
  free(buffer);

  int indice = obtenerIndicePorISBN(isbn);

  if (indice == -1)
  {
    printf("No se encontro un libro con el ISBN %s.\n", isbn);
    return;
  }

  int cantidadAumentar;

  do
  {
    cantidadAumentar = ingresarEntero("Ingrese la cantidad a aumentar al stock: ");
    if (cantidadAumentar <= 0)
    {
      printf("Error: La cantidad a aumentar debe ser mayor que 0.\n");
    }
  } while (cantidadAumentar <= 0);

  libros[indice].stockTotal += cantidadAumentar;
  printf("Stock del libro '%s' aumentado en %d. Nuevo stock total: %d\n",
         libros[indice].titulo, cantidadAumentar, libros[indice].stockTotal);
}

void guardarLibrosEnArchivo(const char *nombreArchivo)
{
  FILE *archivo = fopen(nombreArchivo, "w");

  if (archivo == NULL)
  {
    printf("Error al abrir el archivo '%s' para escritura\n", nombreArchivo);
    return;
  }

  for (int i = 0; i < cantidadLibros; i++)
  {
    Libro libro = libros[i];
    fprintf(archivo, "%s,%s,%s,%s,%d,%d\n", libro.isbn, libro.titulo, libro.autor, libro.categoria, libro.stockTotal, libro.prestados);
  }

  fclose(archivo);

  printf("Se guardaron %d libros en el archivo '%s'\n", cantidadLibros, nombreArchivo);
}

int existeLibro(const char *isbn)
{
  return obtenerIndicePorISBN(isbn) != -1;
}

void aumentarPrestadosLibro(const char *isbn)
{
  int indice = obtenerIndicePorISBN(isbn);
  if (indice != -1)
  {
    libros[indice].prestados++;
  }
}

void disminuirPrestadosLibro(const char *isbn)
{
  int indice = obtenerIndicePorISBN(isbn);

  if (indice != -1)
  {
    libros[indice].prestados--;
  }
}

int libroDisponible(const char *isbn)
{
  int indice = obtenerIndicePorISBN(isbn);
  if (indice != -1)
  {
    return libros[indice].stockTotal - libros[indice].prestados > 0;
  }
  return 0;
}

void reportarLibrosPorCategoria()
{
  if (cantidadLibros == 0)
  {
    printf("No hay libros registrados.\n");
    return;
  }

  ordenarLibrosPorCategoria();

  printf("|%-14s|%-100s|%-50s|%-30s|%-12s|%-10s|\n", "ISBN", "Titulo", "Autor", "Categoria", "Stock Total", "Prestados");
  printf("---------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
  for (int i = 0; i < cantidadLibros; i++)
  {
    Libro libro = libros[i];
    printf("| %-13s|%-100s|%-50s|%-30s| %-11d| %-9d|\n",
           libro.isbn, libro.titulo, libro.autor, libro.categoria, libro.stockTotal, libro.prestados);
  }
}

// Funciones privadas

static int validarISBN(const char *isbn)
{
  if (strlen(isbn) != 13)
  {
    return 0;
  }

  for (int i = 0; i < 13; i++)
  {
    if ((i < 12 && !isdigit(isbn[i])) || (i == 12 && isbn[i] != 'X' && !isdigit(isbn[i])))
    {
      return 0;
    }
  }

  return 1;
}

static Libro ingresarLibro()
{
  Libro nuevoLibro;

  char *buffer;
  int largo, limite, isbnValido;

  do
  {
    printf("Ingrese el ISBN del libro (13 caracteres): ");
    buffer = ingresarTexto();

    largo = strlen(buffer);
    isbnValido = validarISBN(buffer);
    if (largo != 13 || !isbnValido)
    {
      printf("Error: El ISBN debe tener exactamente 13 caracteres y ser valido.\n");
      free(buffer);
    }
  } while (largo != 13 || !isbnValido);

  strncpy(nuevoLibro.isbn, buffer, 13);
  nuevoLibro.isbn[13] = '\0';
  free(buffer);

  limite = sizeof(nuevoLibro.titulo) - 1;

  do
  {
    printf("Ingrese el titulo del libro: ");
    buffer = ingresarTexto();

    largo = strlen(buffer);

    if (largo > limite)
    {
      printf("Error: El titulo no puede exceder los %d caracteres.\n", limite);
      free(buffer);
    }
  } while (largo > limite);

  nuevoLibro.titulo[0] = '\0';
  strncpy(nuevoLibro.titulo, buffer, largo);
  nuevoLibro.titulo[largo] = '\0';
  free(buffer);

  limite = sizeof(nuevoLibro.autor) - 1;

  do
  {
    printf("Ingrese el autor del libro: ");
    buffer = ingresarTexto();

    largo = strlen(buffer);

    if (largo > limite)
    {
      printf("Error: El autor no puede exceder los %d caracteres.\n", limite);
      free(buffer);
    }
  } while (largo > limite);

  nuevoLibro.autor[0] = '\0';
  strncpy(nuevoLibro.autor, buffer, largo);
  nuevoLibro.autor[largo] = '\0';
  free(buffer);

  limite = sizeof(nuevoLibro.categoria) - 1;

  do
  {
    printf("Ingrese la categoria del libro: ");
    buffer = ingresarTexto();

    largo = strlen(buffer);

    if (largo > limite)
    {
      printf("Error: La categoria no puede exceder los %d caracteres.\n", limite);
      free(buffer);
    }
  } while (largo > limite);

  nuevoLibro.categoria[0] = '\0';
  strncpy(nuevoLibro.categoria, buffer, largo);
  nuevoLibro.categoria[largo] = '\0';
  free(buffer);

  do
  {
    nuevoLibro.stockTotal = ingresarEntero("Ingrese el stock total del libro: ");
    if (nuevoLibro.stockTotal < 0)
    {
      printf("Error: El stock total no puede ser negativo.\n");
    }
  } while (nuevoLibro.stockTotal < 0);

  nuevoLibro.prestados = 0;

  return nuevoLibro;
}

static void ordenarLibrosPorISBN()
{
  for (int i = 0; i < cantidadLibros - 1; i++)
  {
    for (int j = 0; j < cantidadLibros - i - 1; j++)
    {
      if (strcmp(libros[j].isbn, libros[j + 1].isbn) > 0)
      {
        Libro temp = libros[j];
        libros[j] = libros[j + 1];
        libros[j + 1] = temp;
      }
    }
  }

  ordenados = 1;
}

static int obtenerIndicePorISBN(const char *isbn)
{
  if (!ordenados)
  {
    ordenarLibrosPorISBN();
  }

  int inicio = 0, fin = cantidadLibros - 1, medio;

  while (inicio <= fin)
  {
    medio = (inicio + fin) / 2;
    int cmp = strcmp(libros[medio].isbn, isbn);

    if (cmp == 0)
    {
      return medio;
    }
    else if (cmp < 0)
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

static void ordenarLibrosPorCategoria()
{
  for (int i = 0; i < cantidadLibros - 1; i++)
  {
    for (int j = 0; j < cantidadLibros - i - 1; j++)
    {
      if (strcmp(libros[j].categoria, libros[j + 1].categoria) > 0)
      {
        Libro temp = libros[j];
        libros[j] = libros[j + 1];
        libros[j + 1] = temp;
      }
    }
  }
}