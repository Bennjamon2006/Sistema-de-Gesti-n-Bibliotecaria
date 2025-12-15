typedef struct
{
  int idPrestamo;
  int rutEstudiante;
  char isbnLibro[14];
  char fechaPrestamo[11];
  char fechaDevolucionEsperada[11];
  int estado; // 0: Pendiente, 1: Devuelto
} Prestamo;

void cargarPrestamosDesdeArchivo(const char *nombreArchivo);
void agregarPrestamo();
void devolverPrestamo();
void guardarPrestamosEnArchivo(const char *nombreArchivo);
int prestamosEstudiantePendientes(int rut);