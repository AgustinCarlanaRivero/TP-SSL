#ifndef SCANNER_H_INCLUDED
#define SCANNER_H_INCLUDED
#include <stdio.h>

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
} ESTADO;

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

/*
typedef enum // Tipos de tokens
{
    IDENTIFICADORTOKEN, CONSTANTETOKEN, MASTOKEN, MENOSTOKEN, MULTIPLICACIONTOKEN, DIVISIONTOKEN, RESTOTOKEN,
    ASIGNACIONTOKEN, PARENTESISABRETOKEN, PARENTESISCIERRATOKEN, COMATOKEN, PUNTOYCOMATOKEN, ERRORGENERALTOKEN,
    ERRORASIGNACION1TOKEN, ERRORASIGNACION2TOKEN, FINTOKEN
} TOKEN;
*/

// Funciones a implementar en scanner.c
void init_tt();
int devolver_columna(int caracter);
int scanner(FILE *archivo);
void agregar_caracter_lexema(char c, int longitud);
bool es_caracter_a_imprimir(int columna, ESTADO actual);

#endif
