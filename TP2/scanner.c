#include "scanner.h"
#include <string.h>
#include <stdio.h>
#include <ctype.h>

char lexema[256];

// Variable global de la tabla de transición
int TT[5][16];

// Inicialización de la tabla de transición
void init_tt(){

    TT[E0][LETRA] = E1;
    TT[E0][DIGITO] = E2;
    TT[E0][ESPACIO] = E0;
    TT[E0][MAS] = T_MAS;
    TT[E0][MENOS] = T_MENOS;
    TT[E0][MULTIPLICACION] = T_MULTIPLICACION;
    TT[E0][DIVISION] = T_DIVISION;
    TT[E0][RESTO] = T_RESTO;
    TT[E0][DOSPUNTOS] = E3;
    TT[E0][IGUAL] = ERROR_ASIGNACION2;
    TT[E0][PARENTESISABRE] = T_PARENTESISABRE;
    TT[E0][PARENTESISCIERRA] = T_PARENTESISCIERRA;
    TT[E0][COMA] = T_COMA;
    TT[E0][PUNTOYCOMA] = T_PUNTOYCOMA;
    TT[E0][OTRO] = E4;
    TT[E0][FDC] = T_FINDEARCHIVO;

    TT[E1][LETRA] = E1;
    TT[E1][DIGITO] = E1;
    TT[E1][ESPACIO] = T_IDENTIFICADOR;
    TT[E1][OTRO] = T_IDENTIFICADOR;
    TT[E1][MAS] = T_IDENTIFICADOR;
    TT[E1][MENOS] = T_IDENTIFICADOR;
    TT[E1][MULTIPLICACION] = T_IDENTIFICADOR;
    TT[E1][DIVISION] = T_IDENTIFICADOR;
    TT[E1][RESTO] = T_IDENTIFICADOR;
    TT[E1][DOSPUNTOS] = T_IDENTIFICADOR;
    TT[E1][IGUAL] = T_IDENTIFICADOR;
    TT[E1][PARENTESISABRE] = T_IDENTIFICADOR;
    TT[E1][PARENTESISCIERRA] = T_IDENTIFICADOR;
    TT[E1][COMA] = T_IDENTIFICADOR;
    TT[E1][PUNTOYCOMA] = T_IDENTIFICADOR;
    TT[E1][FDC] = T_IDENTIFICADOR;

    TT[E2][LETRA] = T_CONSTANTE;
    TT[E2][DIGITO] = E2;
    TT[E2][ESPACIO] = T_CONSTANTE;
    TT[E2][MAS] = T_CONSTANTE;
    TT[E2][MENOS] = T_CONSTANTE;
    TT[E2][MULTIPLICACION] = T_CONSTANTE;
    TT[E2][DIVISION] = T_CONSTANTE;
    TT[E2][RESTO]= T_CONSTANTE;
    TT[E2][DOSPUNTOS]= T_CONSTANTE;
    TT[E2][IGUAL]= T_CONSTANTE;
    TT[E2][PARENTESISABRE]= T_CONSTANTE;
    TT[E2][PARENTESISCIERRA]= T_CONSTANTE;
    TT[E2][COMA]= T_CONSTANTE;
    TT[E2][PUNTOYCOMA]= T_CONSTANTE;
    TT[E2][OTRO] = T_CONSTANTE;
    TT[E2][FDC] = T_CONSTANTE;

    TT[E3][LETRA] = ERROR_ASIGNACION1;
    TT[E3][DIGITO] = ERROR_ASIGNACION1;
    TT[E3][ESPACIO] = ERROR_ASIGNACION1;
    TT[E3][MAS] = ERROR_ASIGNACION1;
    TT[E3][MENOS] = ERROR_ASIGNACION1;
    TT[E3][MULTIPLICACION] = ERROR_ASIGNACION1;
    TT[E3][DIVISION] = ERROR_ASIGNACION1;
    TT[E3][RESTO] = ERROR_ASIGNACION1;
    TT[E3][DOSPUNTOS] = ERROR_ASIGNACION1;
    TT[E3][IGUAL] = T_ASIGNACION;
    TT[E3][PARENTESISABRE] = ERROR_ASIGNACION1;
    TT[E3][PARENTESISCIERRA] = ERROR_ASIGNACION1;
    TT[E3][COMA] = ERROR_ASIGNACION1;
    TT[E3][PUNTOYCOMA] = ERROR_ASIGNACION1;
    TT[E3][OTRO] = ERROR_ASIGNACION1;
    TT[E3][FDC] = ERROR_ASIGNACION1;

    TT[E4][LETRA] = ERROR_GENERAL;
    TT[E4][DIGITO] = ERROR_GENERAL;
    TT[E4][ESPACIO] = ERROR_GENERAL;
    TT[E4][MAS] = ERROR_GENERAL;
    TT[E4][MENOS] = ERROR_GENERAL;
    TT[E4][MULTIPLICACION] = ERROR_GENERAL;
    TT[E4][DIVISION] = ERROR_GENERAL;
    TT[E4][RESTO] = ERROR_GENERAL;
    TT[E4][DOSPUNTOS] = ERROR_GENERAL;
    TT[E4][IGUAL] = ERROR_GENERAL;
    TT[E4][PARENTESISABRE] = ERROR_GENERAL;
    TT[E4][PARENTESISCIERRA] = ERROR_GENERAL;
    TT[E4][COMA] = ERROR_GENERAL;
    TT[E4][PUNTOYCOMA] = ERROR_GENERAL;
    TT[E4][OTRO] = E4;
    TT[E4][FDC] = ERROR_GENERAL;
}

// Función que devuelve el índice de columna en la tabla de transición
int devolver_columna(int caracter) {
    if (caracter == EOF) return FDC;
    if (isalpha(caracter)) return LETRA;
    if (isdigit(caracter)) return DIGITO;
    if (isspace(caracter)) return ESPACIO;
    switch (caracter) {
        case '+': return MAS;
        case '-': return MENOS;
        case '*': return MULTIPLICACION;
        case '/': return DIVISION;
        case '%': return RESTO;
        case ':': return DOSPUNTOS;
        case '=': return IGUAL;
        case '(': return PARENTESISABRE;
        case ')': return PARENTESISCIERRA;
        case ',': return COMA;
        case ';': return PUNTOYCOMA;
        default: return OTRO;
    }
}

// Función principal del scanner
int scanner(FILE *archivo) {
    
    int columna;
    int caracter;
    ESTADO actual = E0;
    int longitud = 0;

    while (actual < T_IDENTIFICADOR) // Mientras sea un estado no aceptor
    {   
        caracter = getc(archivo);
        columna = devolver_columna(caracter);
        actual = TT[actual][columna];
        if (es_caracter_a_imprimir(columna, actual)){
            agregar_caracter_lexema(caracter, longitud);
            longitud++;
        }
    }

    if (actual == T_IDENTIFICADOR || actual == T_CONSTANTE || actual == ERROR_ASIGNACION1 || actual == ERROR_GENERAL)
        ungetc(caracter, archivo);

    return actual; // Retorna como token el estado aceptor
}

// Función que agrega un caracter al lexema
void agregar_caracter_lexema(char c, int longitud) {
    if (longitud < 255) {
        lexema[longitud] = c;
        lexema[longitud + 1] = '\0';  // Termina con el carácter nulo
    }
}

//Verificamos si son caracteres que se deben imprimir
bool es_caracter_a_imprimir(int columna, ESTADO actual){
    if (columna == ESPACIO || columna == FDC)
        return false;
        
    if(actual >= 100){ // Si el estado es aceptor
        switch (actual){   // Si es un estado "con centinela" retorna true
            case T_IDENTIFICADOR:
                return false;
            case T_CONSTANTE:
                return false;
            case ERROR_ASIGNACION1:
                return false;
            case ERROR_GENERAL:
                return false;
            default:
                return true;
        }
    }
    return true;
}

