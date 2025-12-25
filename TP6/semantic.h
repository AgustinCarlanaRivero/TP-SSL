#ifndef SEMANTIC_H_INCLUDE
#define SEMANTIC_H_INCLUDE

#include "symbol.h"
#include "parser.h"

char* temporal();
void comenzar();
void terminar(void);
void asignar(char* varIzq, char* varDer);
void leer_id(char* id);
void escribir_expr(char* expr);
char* gen_infijo(char* pIzq, char op, char* pDer);
char* invertir(char* id);
void declarar(char* id);
bool verificar_var(char* id);

#endif 