#include <stdio.h>
#include "scanner.h"
#include "parser.h"

extern FILE* archivo;

int main(int argc, char *argv[])
{
    // Inicializar la tabla de transición
    init_tt();

    if (argc != 2){
        printf("No se ingresaron todos los argumentos\n");
        return 1;
    }

    // Abrir el archivo en modo lectura
    archivo = fopen(argv[1], "r");
    if (!archivo){
        printf("No se pudo abrir el archivo %s\n", argv[1]);
        return 1;
    }

    parser();
    
    // Cerrar el archivo
    fclose(archivo);

    return 0;
}