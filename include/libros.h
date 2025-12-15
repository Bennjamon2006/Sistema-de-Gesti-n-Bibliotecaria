typedef struct
{
  char isbn[14];
  char titulo[100];
  char autor[50];
  char categoria[30];
  int stockTotal;
  int prestados;
} Libro;

void cargarLibrosDesdeArchivo(const char *nombreArchivo);
void agregarLibro();
void buscarLibroPorISBN();
void aumentarStockLibro();
void guardarLibrosEnArchivo(const char *nombreArchivo);

int existeLibro(const char *isbn);
void aumentarPrestadosLibro(const char *isbn);
void disminuirPrestadosLibro(const char *isbn);
int libroDisponible(const char *isbn);
void reportarLibrosPorCategoria();