#ifndef SYMBOL_H_INCLUDED
#define SYMBOL_H_INCLUDED

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_TABLA 100   // Tamanio max de la tabla

bool buscar(char* id);
void colocar(char* id);
bool definir(char* id); // Semantic pide definir una nueva var
bool verificar(char* id); // Semantic usa una var

#endif //SYMBOL_H_INCLUDED
