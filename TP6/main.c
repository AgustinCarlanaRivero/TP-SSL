#include <stdio.h>
#include "parser.h"
#include "scanner.h"
#include "semantic.h"
#include "symbol.h"

extern int yynerrs; // errores sintacticos
extern int yylexerrs; // errores lexicos
extern int yysemerrs; // errores semanticos

int main() {

    int resultado = yyparse(); 

    if (resultado == 1) { // Hubo errores
        printf("Errores sintácticos: %d - Errores léxicos: %d - Errores semánticos: %d\n", yynerrs, yylexerrs, yysemerrs);
     //   return 1;
    }

    return 0;
}