#include <stdio.h>
#include "scanner.h"

//Declaramos el lexema como variable global
extern char lexema[256];

void imprimir_token(int token);

int main(int argc, char *argv[])
{
    // Inicializar la tabla de transición
    init_tt();

    if (argc != 2){
        printf("No se ingresaron todos los argumentos\n");
        return 1;
    }

    // Abrir el archivo en modo lectura
    FILE *archivo = fopen(argv[1], "r");
    if (!archivo){
        printf("No se pudo abrir el archivo %s\n", argv[1]);
        return 1;
    }

    int token;
    // Ejecutar el scanner hasta llegar al final del archivo
    do{
        token = scanner(archivo);
        imprimir_token(token);
    } while (token != T_FINDEARCHIVO);

    // Cerrar el archivo
    fclose(archivo);

    return 0;
}

// Función para imprimir el token en base a su tipo
void imprimir_token(int token)
{
    switch (token)
    {
    case T_IDENTIFICADOR:
        printf("Identificador '%s'\n", lexema);
        break;
    case T_CONSTANTE:
        printf("Constante '%s'\n", lexema);
        break;
    case T_MAS:
        printf("Mas '+'\n");
        break;
    case T_MENOS:
        printf("Menos '-'\n");
        break;
    case T_MULTIPLICACION:
        printf("Multiplicacion '*'\n");
        break;
    case T_DIVISION:
        printf("Division '/'\n");
        break;
    case T_RESTO:
        printf("Resto '%%'\n");
        break;
    case T_ASIGNACION:
        printf("Asignacion ':='\n");
        break;
    case T_PARENTESISABRE:
        printf("Parentesis que abre '('\n");
        break;
    case T_PARENTESISCIERRA:
        printf("Parentesis que cierra ')'\n");
        break;
    case T_COMA:
        printf("Coma ','\n");
        break;
    case T_PUNTOYCOMA:
        printf("Punto y coma ';'\n");
        break;
    case T_FINDEARCHIVO:
        break;
    case ERROR_GENERAL:
        printf("Error general '%s'\n", lexema);
        break;
    case ERROR_ASIGNACION1:
        printf("Error en asignacion por : solo ':'\n");
        break;
    case ERROR_ASIGNACION2:
        printf("Error en asignacion por = solo '='\n");
        break;
    default:
        printf("Token desconocido: %d\n", token);
        break;
    }
}
