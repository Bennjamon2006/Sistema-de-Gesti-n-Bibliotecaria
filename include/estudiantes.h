typedef struct
{
  int rut;
  char nombre[51];
  char carrera[51];
  int anioIngreso;
} Estudiante;

void cargarEstudiantesDesdeArchivo(const char *nombreArchivo);
void agregarEstudiante();
void buscarEstudiante();
void listarEstudiantes();
void guardarEstudiantesEnArchivo(const char *nombreArchivo);

int existeEstudiante(int rut);
void reportarEstudiantesPrestamistas();