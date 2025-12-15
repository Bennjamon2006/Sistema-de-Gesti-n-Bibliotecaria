#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <utils/ui.h>

void mostrarMenu(char *cadenas[])
{
  limpiarPantalla();
  printf("------ %s ------\n", cadenas[0]);

  int i = 1;

  while (cadenas[i] != NULL)
  {
    printf("%d) %s\n", i, cadenas[i]);
    i++;
  }

  printf("0) Salir\n");
}

void limpiarPantalla()
{
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

void esperarTecla()
{
#if _WIN32 || _WIN64
  system("pause");
  return;
#endif

  struct termios oldt, newt;

  // Limpiar el buffer de entrada
  tcflush(STDIN_FILENO, TCIFLUSH);

  // Guardar la configuracion actual de la terminal
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;

  // Deshabilitar el modo canonico y el eco
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);

  printf("Presione cualquier tecla para continuar...\n");
  getchar();

  // Restaurar la configuracion original de la terminal
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}