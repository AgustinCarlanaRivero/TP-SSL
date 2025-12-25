#include <stdio.h>
#include <stdlib.h>
#include "tabla.h" 

int main (int numArgs, char *argumentos[])

 {
    if (numArgs <= 2) {
        printf("No se pasaron los parametros correctamente, por favor ingrese: %s inicio fin incremento \n", argumentos[0]);
        return 1;
    }

    // CONVERTIMOS LOS ARGUMENTOS (strings) A VALORES NUMERICOS USANDO LA FUNCION ATOF DE <STDLIB.H>
    double inicio = atof(argumentos[1]);
    double fin = atof(argumentos[2]);
    double incremento;

    if (numArgs == 4) {
        incremento = atof(argumentos[3]);
    } else {
        incremento = 1.00;
    }

    // LLAMAMOS A LA FUNCION DECLARADA EN EL ENCABEZADO QUE CORRESPONDE A TABLA.C
    impresion(inicio, fin, incremento);

    return 0;
}
