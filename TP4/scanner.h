#ifndef SCANNER_H_INCLUDED
#define SCANNER_H_INCLUDED
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef enum {
    PROGRAMA, 
    FIN, 
    ENTERO, 
    ESCRIBIR, 
    LEER
} tokens_palabras_reservadas;


typedef enum // Estados posibles del autómata
{
    E0, E1, E2, E3, E4, 
    T_IDENTIFICADOR = 100,
    T_CONSTANTE = 101,
    T_MAS = 102,
    T_MENOS = 103,
    T_MULTIPLICACION = 104,
    T_DIVISION = 105,
    T_RESTO = 106,
    T_ASIGNACION = 107,
    T_PARENTESISABRE = 108,
    T_PARENTESISCIERRA = 109,
    T_COMA = 110,
    T_PUNTOYCOMA = 111,
    T_FINDEARCHIVO = 112,
    ERROR_GENERAL = 200,
    ERROR_ASIGNACION1 = 201, // Error por ':' solo
    ERROR_ASIGNACION2 = 202  // Error por '=' solo
} estado_token;

typedef enum // Tipos de caracteres reconocidos
{
    LETRA,
    DIGITO,
    ESPACIO,
    MAS,
    MENOS,
    MULTIPLICACION,
    DIVISION,
    RESTO,
    DOSPUNTOS,
    IGUAL,
    PARENTESISABRE, 
    PARENTESISCIERRA, 
    COMA, 
    PUNTOYCOMA, 
    OTRO, 
    FDC
} CARACTER;

// Escaner 
void init_tt();
CARACTER devolver_columna(int caracter);
estado_token scanner();
void agregar_caracter_lexema(char c, int longitud);
bool es_caracter_a_imprimir(int columna, estado_token actual);

// Escaner - Parser
estado_token prox_token();
void match(estado_token);
int buscarPalabraReservada (char*);
void error_sintactico(estado_token);
char* imprimir_token(estado_token);

#endif