#include <stdio.h>
#include "parser.h"

extern int yynerrs; // errores sintacticos
extern int yylexerrs; // errores lexicos

int main() {

    int resultado = yyparse(); // Inicia el analisis sintactico
    switch(resultado) {
        case 0: 
            printf("Compilacion terminada con exito\n");
            break;
        case 1: 
            printf("Errores de compilacion\n");
            break;
        case 2:
            printf("ERROR - Memoria Insuficiente\n");
            break; 
    }

    printf("Errors sintacticos: %d - Errores lexicos: %d\n", yynerrs, yylexerrs);
    return 0;
}