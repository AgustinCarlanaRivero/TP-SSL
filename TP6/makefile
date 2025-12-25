# Variables de compilacion
CC = gcc
CFLAGS = -Wall -pedantic-errors -std=c2x 

# Archivos de entrada
LEX_SRC = scanner.l
YACC_SRC = parser.y
SRC = main.c

# Archivos generados por flex y bison
LEX_C = scanner.c
LEX_H = scanner.h
YACC_C = parser.c
YACC_H = parser.h

# Archivos objeto y ejecutable
OBJ = main.o scanner.o parser.o symbol.o semantic.o
OUTFILE = transpiler

# Regla Principal
all: $(OUTFILE) 

# Compilar el ejecutable
$(OUTFILE): $(OBJ)
	$(CC) $(OBJ) -o $(OUTFILE) -L/usr/lib/ -lfl

# Ejecutar flex y bison
$(LEX_C) $(LEX_H): $(LEX_SRC)
	flex -o $(LEX_C) $(LEX_SRC) 

$(YACC_C) $(YACC_H): $(YACC_SRC)
	bison $(YACC_SRC)

# Compilar archivos objeto
main.o: main.c $(LEX_H) $(YACC_H)
	$(CC) $(CFLAGS) -c main.c -o main.o

scanner.o: $(LEX_C) $(YACC_H)
	$(CC) $(CFLAGS) -c $(LEX_C) -o scanner.o

parser.o: $(YACC_C) $(LEX_H)
	$(CC) $(CFLAGS) -c $(YACC_C) -o parser.o

symbol.o: symbol.c symbol.h
	$(CC) $(CFLAGS) -c symbol.c -o symbol.o

semantic.o: semantic.c semantic.h
	$(CC) $(CFLAGS) -c semantic.c -o semantic.o


# Limpieza de archivos
clean:
	rm -f $(OBJ) $(OUTFILE) $(LEX_C) $(LEX_H) $(YACC_C) $(YACC_H)
 
# Ejecutar el programa
run: all
	./$(OUTFILE) < entradaok.txt > mainok.c