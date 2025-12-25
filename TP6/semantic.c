#include "semantic.h"

// Contador global para los temporales
int contadorTemporales = 1;
int yysemerrs = 0;

// Función para generar un nuevo temporal
char* temporal() {
    char* buffer = malloc(10);
    sprintf(buffer, "_Temp%d", contadorTemporales);
    contadorTemporales++;
    return buffer;
}

// Función para comenzar el programa
void comenzar(){
    printf("#include <stdio.h>\n\nint main(void) { \n");
}

// Función para terminar el programa
void terminar(void){
    printf("\treturn 0;\n}\n");
}

// Función para asignar una expresión a una variable
void asignar(char* varIzq, char* varDer){
    
    if (verificar_var(varIzq) && varDer)
        printf("\t%s = %s; \n", varIzq, varDer);
}

// Función para leer un identificador
void leer_id(char *id){
    if(verificar_var(id))
        printf("\tscanf(%c%cd%c, &%s);\n",34,37,34,id);
}

// Función para escribir una expresión
void escribir_expr(char* expr){
    printf("\tprintf(%c%cd\\n%c,%s);\n",34,37,34,expr);
}

// Función para declarar una variable
void declarar(char* id){
    if(!definir(id)) {
        char cadena[70] = "Error semantico: Redeclaracion de la variable "; // agregue una longitud para que no tire segmentation fault
        strcat(cadena, id);
        yyerror(cadena); 
        yysemerrs++;
    } else {
        printf("\tint %s; \n", id);
    }
    
}

// Función para generar el código de una operación infija

char* gen_infijo(char* pIzq, char op, char* pDer){
    char* temp = temporal();
    declarar(temp);
    
    char* expresion = malloc(strlen(pIzq) + 4 + strlen(pDer) + 1);
    sprintf(expresion, "%s%c%s", pIzq, op, pDer);
    asignar(temp, expresion);

    return temp;
}

// Función para invertir el signo de una expresión
char* invertir(char* id){
    if (verificar_var(id)){
        char* temp = temporal();
        declarar(temp);
        char* buffer = malloc(strlen(id) + 1);
        sprintf(buffer, "-%s", id);
        asignar(temp, buffer);
        return temp;
    } 
    return NULL;
}

bool verificar_var(char* id) {
    
    if(!verificar(id)){
        char cadena[50] = "Error semantico: Variable no declarada "; // agregue una longitud para que no tire segmentation fault
        strcat(cadena, id);
        yyerror(cadena); 
        yysemerrs++;
        return false;
    }

    return true;
}