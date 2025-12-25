#include <stdio.h>
#include <assert.h>
#include "tabla.h"
#include "conversion.h"

void impresion(float inicio, float final, float incremento){
    float numero_convertido;

    assert(inicio > 0);         // No nos interesa el sentido de la velocidad.
    assert(inicio <= final);    // Procuramos que se muestre al menos un valor.
    assert(incremento > 0);     // Para evitar bucles infinitos.

    printf("|%12s|", "Nudos");
    printf("%12s| \n", "Km/h");

    while (inicio <= final) {
        printf("|%12.2f|", inicio);

        numero_convertido = conversion(inicio);

        printf("%12.3f| \n", numero_convertido);

        inicio += incremento;
    }
}