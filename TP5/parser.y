%code top{
#include <stdio.h>
#include "scanner.h"
}

%code provides {
void yyerror(const char *s);
int yyparse();
extern int yylexerrs;
extern int yynerrs;
}

%token IDENTIFICADOR CONSTANTE PROGRAMA LEER ESCRIBIR FIN ENTERO
%token ASIGNACION ":="
%left '+' '-'
%left '*' '/' '%'
%precedence UMINUS
%token '(' ')'

%defines "parser.h"
%output "parser.c"

%define parse.error verbose
%start errores

%%
// Definicion de reglas

errores: 
    programa { if (yynerrs || yylexerrs) YYABORT;}
    ;

programa:
    PROGRAMA IDENTIFICADOR {printf("programa: %s \n", yytext);} listasentencias FIN
    ;

listasentencias:
    listasentencias sentencia
    | sentencia
    ;

sentencia:
    ENTERO IDENTIFICADOR { printf("Sentencia declaracion: %s\n", yytext); } ';' 
    | LEER '('listaidentificadores ')'';' { 
        printf("Sentencia leer\n");
    }
    | ESCRIBIR '(' listaexpresion ')' ';' {
        printf("Sentencia escribir\n");   
    }
    | IDENTIFICADOR ":=" expresion ';' { 
        printf("Sentencia asignacion\n"); 
    }
    | error ';'
    ;

listaidentificadores: 
    IDENTIFICADOR
    | listaidentificadores ',' IDENTIFICADOR
    ;

listaexpresion:
    expresion
    | listaexpresion ',' expresion    
    ;

expresion:
    expresion '+' expresion { 
        printf("suma\n"); 
    }
    | expresion '-' expresion { 
        printf("resta\n"); 
    }
    | expresion '*' expresion { 
        printf("multiplicacion\n"); 
    }
    | expresion '/' expresion { 
        printf("division\n"); 
    }
    | expresion '%' expresion { 
        printf("modulo\n"); 
    }
    | '-' expresion %prec UMINUS { 
        printf("inversion\n"); 
    }
    | IDENTIFICADOR 
    | CONSTANTE 
    | '(' {printf("abre parentesis\n");} expresion ')' {printf("cierra parentesis\n");}
    ;


%%
int yylexerrs = 0;

void yyerror(const char *s) {
    printf("linea #%d: %s\n", yylineno, s);
}
