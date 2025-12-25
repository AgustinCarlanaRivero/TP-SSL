%code top{
    #include <stdio.h>
    #include "scanner.h"
    #include "semantic.h"
}

%union{
    char *sval;
}

%code provides {
    void yyerror(const char *s);
    int yyparse();
    extern int yylexerrs;
    extern int yynerrs;
    extern int yysemerrs;
}


%type<sval> listasentencias sentencia listaexpresion expresion error

%token <sval> IDENTIFICADOR CONSTANTE PROGRAMA LEER ESCRIBIR FIN ENTERO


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

errores: 
    programa { if (yynerrs || yylexerrs || yysemerrs) YYABORT;}
    ;

programa:
    PROGRAMA IDENTIFICADOR { comenzar(); } listasentencias FIN { terminar(); }
    ;

listasentencias:
    listasentencias sentencia
    | sentencia
    ;

sentencia:
    ENTERO IDENTIFICADOR ';' { declarar($2); } 
    | LEER '('listaidentificadores ')'';'
    | ESCRIBIR '(' listaexpresion ')' ';'
    | IDENTIFICADOR ":=" expresion ';' { asignar($1, $3); }
    | IDENTIFICADOR ';' {verificar_var($1);}
    | error ';'
    ;

listaidentificadores: 
    IDENTIFICADOR { leer_id($1); }
    | listaidentificadores ',' IDENTIFICADOR { leer_id($3); }
    ;

listaexpresion:
    expresion { escribir_expr($1); }
    | listaexpresion ',' expresion { escribir_expr($3); }
    ;

expresion:
    expresion '+' expresion { $$ = gen_infijo($1, '+', $3); }
    | expresion '-' expresion { $$ = gen_infijo($1, '-', $3); }
    | expresion '*' expresion { $$ = gen_infijo($1, '*', $3); }
    | expresion '/' expresion { $$ = gen_infijo($1, '/', $3); }
    | expresion '%' expresion { $$ = gen_infijo($1, '%', $3); }
    | '-' expresion %prec UMINUS { $$ = invertir($2); }
    | IDENTIFICADOR {verificar_var($1);}
    | CONSTANTE
    | '(' expresion ')' { $$ = $2; }
    ;

%%
int yylexerrs = 0;

void yyerror(const char *s) {
    printf("linea #%d: %s\n", yylineno, s);
}