#include "parser.h"

extern char lexema[256];

FILE* archivo;

void parser() {  // entrada inicial del parser 
    programa();
    match(T_FINDEARCHIVO);
}

void programa(){
    match(PROGRAMA);
    match(T_IDENTIFICADOR);
    printf("Programa: %s\n", lexema);
    listaSentencias();
    match(FIN);
    printf("Fin\n");
}

void listaSentencias() {
    sentencia();
    estado_token token = prox_token();
    while (token == ENTERO || token == T_IDENTIFICADOR || token == LEER || token == ESCRIBIR) {
        sentencia();
        token = prox_token();
    }
}  

void sentencia(){
    estado_token token = prox_token();
    switch(token) {
        case ENTERO:
            printf("Sentencia declaracion\n");
            match(ENTERO);
            match(T_IDENTIFICADOR);
            match(T_PUNTOYCOMA);
            break;
        case T_IDENTIFICADOR: 
            printf("Sentencia asignacion\n");
            match(T_IDENTIFICADOR);
            match(T_ASIGNACION);
            expresion();
            match(T_PUNTOYCOMA);
            break;
        case LEER:
            printf("Sentencia leer\n");
            match(LEER);
            match(T_PARENTESISABRE);
            listaIdentificadores();
            match(T_PARENTESISCIERRA);
            match(T_PUNTOYCOMA);
            break;
        case ESCRIBIR:
            printf("Sentencia escribir\n");
            match(ESCRIBIR);
            match(T_PARENTESISABRE);
            listaExpresiones();
            match(T_PARENTESISCIERRA);
            match(T_PUNTOYCOMA);
            break;
        default:
            error_sintactico(token);
            break;
    }
}

void listaIdentificadores(){
    match(T_IDENTIFICADOR);
    while(prox_token() == T_COMA){
        match(T_COMA);
        match(T_IDENTIFICADOR);
    }
}

void listaExpresiones(){
    expresion();
    while (prox_token() == T_COMA) {
        match(T_COMA);
        expresion();
    }

}

void expresion() {
    termino();
    estado_token token = prox_token();
    switch(token){
        case T_MAS:
            match(T_MAS);
            expresion();
            break;
        case T_MENOS:
            match(T_MENOS);
            expresion();
            break;
        default:
            return;
    }
}

void termino(){
    primaria();
    estado_token token = prox_token();
    switch(token){
        case T_MULTIPLICACION:
            match(T_MULTIPLICACION);
            termino();
            break;
        case T_DIVISION:
            match(T_DIVISION);
            termino();
            break;
        case T_RESTO:
            match(T_RESTO);
            termino();
            break;
        default:
            return;
    }
}

void primaria(){
    estado_token token = prox_token();
    switch (token){
        case T_IDENTIFICADOR:
        case T_CONSTANTE:
            match(token);
            break;
        case T_PARENTESISABRE:
            match(token);
            expresion();
            match(T_PARENTESISCIERRA);
            break;
        case T_MENOS:
            match(token);
            expresion();
            break;
        default:
            break;
    } 
}