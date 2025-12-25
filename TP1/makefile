# Variables de compilación
CC = gcc
CFLAGS = -Wall -pedantic-errors -std=c2x

# Archivos fuente y objeto
SRC = $(wildcard *.c)
OBJ = $(SRC:%.c=%.o)
OUTFILE = prog

# Reglas
.PHONY: all clean run

all: $(OUTFILE)

# Regla para compilar el ejecutable
$(OUTFILE): $(OBJ)
	$(CC) $(OBJ) -o $(OUTFILE)

# Regla para compilar archivos objeto
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Limpieza de archivos
clean:
	rm -f $(OBJ)
	rm -f $(OUTFILE)

# Ejecutar el programa
run: all
	./$(OUTFILE)






