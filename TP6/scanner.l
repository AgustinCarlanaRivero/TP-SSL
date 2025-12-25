%{
// esto es lo ya hecho en el tp3, no agregamos nada nuevo.
#include <stdlib.h>
#include <string.h>
#include "parser.h"
%}

%option outfile="scanner.c"
%option header-file="scanner.h"
%option noinput
%option nounput 
%option yylineno

digito  [0-9]
letra   [a-zA-Z]
identificador {letra}({letra}|{digito})* 
espacio [[:space:]] 
caracterInvalido [[:punct:]]{-}[\();,+*/%-]

%%
"programa"              return PROGRAMA;
"entero"                return ENTERO;
"leer"                  return LEER;
"escribir"              return ESCRIBIR;
"fin"                   return FIN;

":="                    return ASIGNACION;
{digito}+               {yylval.sval = strdup(yytext); return CONSTANTE;}
{identificador}         {yylval.sval = strdup(yytext); return IDENTIFICADOR;} 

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

"//".*                  { /* Ignorar comentarios de una linea */ }

{identificador}{caracterInvalido}({letra}|{digito}|{caracterInvalido})* {
    char cadena[] = "Error lexico: identificador invalido: ";
    strcat(cadena, yytext);
    yyerror(cadena); 
    yylexerrs++;
}

{digito}+{letra}({digito}|{letra})* { 
    char cadena[] = "Error lexico: constante invalida: ";
    strcat(cadena, yytext);
    yyerror(cadena);
    yylexerrs++;
}

{espacio}+               ;

{caracterInvalido}+    {
    char cadena[] = "Error lexico: cadena desconocida: ";
    strcat(cadena, yytext);
    yyerror(cadena); 
    yylexerrs++;
    }

%%

