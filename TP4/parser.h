#ifndef PARSER_H_INCLUDED
#define PARSER_H_INCLUDED

#include <stdio.h>
#include "scanner.h"

void parser();
void programa();         
void listaSentencias(); 
void sentencia();
void listaIdentificadores();
void listaExpresiones();
void expresion();
void termino();
void primaria();

#endif