#include <stdio.h>
#include "tokens.h"
#include "scanner.h"


// Tabla de nombres de tokens
char *token_names[] = {"Fin de Archivo", "Identificador", "Constante", "Asignacion", "Programa", "Leer", "Escribir", "Fin", "Entero"};

// Función principal
int main() {
    enum TOKEN t;
    while ((t = yylex()) != FDT){  // Mientras no se llegue al final del archivo
        switch(t){
            case IDENTIFICADOR:
            case CONSTANTE:
                printf("Token: %s\t\tlexema: %s\n", token_names[t], yytext);  // Imprimir el token y su valor
                break;
            case ASIGNACION:
            case PROGRAMA:
            case LEER:
            case ESCRIBIR:
            case FIN:
            case ENTERO:
                printf("Token: %s\n", token_names[t]);  // Imprimir el token solo
                break;
            default:
                printf("Token: '%c'\n", t); // Imprimir el token solo, pero entre comillas
                break;
        }
    }
    printf("Token: %s\n", token_names[t]);  // Imprimir el token de Fin de Archivo

    return 0;
}