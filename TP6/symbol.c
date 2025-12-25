#include "symbol.h"

static char* tablaSimbolos[TAM_TABLA];   // char** ts []; PREGUNTAR
static int cant_simbolos = 0;

// Funcion para buscar un identificador en la tabla de simbolos
bool buscar(char* id) {
    for (int i = 0; i < cant_simbolos; i++) {
        if (strcmp(tablaSimbolos[i], id) == 0) {
            return true;
        }
    }
    return false;
}

// Funcion para agregar un identificador a la tabla de simbolos
void colocar(char* id) {
    if (cant_simbolos < TAM_TABLA) {
        tablaSimbolos[cant_simbolos] = strdup(id);
        cant_simbolos++;
    /*} else { // REVISAR SI EL PROFE DICE QUE LA TABLA NO TIENE QUE TENER LIMITE
        fprintf(stderr, "Error: La tabla de simbolos esta llena.\n");
        exit(EXIT_FAILURE);
    } */
    } 
}

// Funcion para definir una nueva variable
bool definir(char* id) {
    if (buscar(id)) {
        return false;  // Lo esta redeclarando
    }
    colocar(id);
    return true;
}

// Funcion para verificar el uso de una variable
bool verificar(char* id) {
    if (!buscar(id)) {
        return false; // nunca la declaro
    }
    return true;
}
