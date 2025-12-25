%{
#include <stdio.h>
#include "tokens.h"
%}

%option outfile="scanner.c"
%option header-file="scanner.h"
%option noinput
%option nounput 
            
digito  [0-9]
letra   [a-zA-Z]
identificador {letra}({letra}|{digito})*
espacio [ \t\n] 
caracterInvalido [^a-zA-Z0-9 \t\n\();,+*/-]

%%
"programa"              return PROGRAMA;
"entero"                return ENTERO;
"leer"                  return LEER;
"escribir"              return ESCRIBIR;
"fin"                   return FIN;

":="                    return ASIGNACION;
{digito}+               return CONSTANTE;
{identificador}         return IDENTIFICADOR;

"+"                     return '+';
"-"                     return '-';
"*"                     return '*';
"/"                     return '/';
","                     return ',';
";"                     return ';';
"("                     return '(';
")"                     return ')';
"%"                     return '%';
"."                     return '.';

"//".*                  { /* Ignorar comentarios de una línea */ }

{identificador}{caracterInvalido}({letra}|{digito}|{caracterInvalido})* { 
    printf("Error léxico: identificador inválido: %s\n", yytext); 
}

{digito}+{letra}({digito}|{letra})* { 
    printf("Error léxico: constante inválida: %s\n", yytext); 
}

{espacio}+               ;

{caracterInvalido}+    { printf("Error léxico: cadena desconocida: %s\n", yytext); }

%%





