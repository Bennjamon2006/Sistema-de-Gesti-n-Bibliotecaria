#include <stdlib.h>
#include <stdio.h>
#include <utils/entrada.h>

char *ingresarTexto()
{
  int c, i = 0, tam = 10;

  char *cadena = (char *)malloc(tam * sizeof(char));

  if (cadena == NULL)
  {
    printf("Error al asignar memoria\n");
    exit(1);
  }

  while ((c = getchar()) != '\n' && c != EOF)
  {
    cadena[i++] = (char)c;

    if (i >= tam)
    {
      tam *= 2;

      char *nueva_cadena = (char *)realloc(cadena, tam * sizeof(char));

      if (nueva_cadena == NULL)
      {
        printf("Error al reasignar memoria\n");
        free(cadena);
        exit(1);
      }

      cadena = nueva_cadena;
    }
  }

  cadena[i] = '\0';

  return cadena;
}

int ingresarEntero(const char *mensaje)
{

  int valor;
  char *entrada, final;

  do
  {
    printf("%s", mensaje);
    entrada = ingresarTexto();

    final = '\0';

    if (sscanf(entrada, "%d%c", &valor, &final) != 1 || final != '\0')
    {
      printf("Entrada invalida. Por favor, ingrese un numero entero.\n");
    }
    else
    {
      free(entrada);
      break;
    }

    free(entrada);

  } while (1);

  return valor;
}