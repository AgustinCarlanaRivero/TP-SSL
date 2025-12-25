# **Resultados:**

***1. Muestre un comando que permita compilar todo el proyecto (sin el makefile) de  acuerdo a los lineamientos del curso (adherir estrictamente al estándar).***
   
gcc -std=c2x main.c tabla.c conversion.c -o convertirANudos
   
***2. Compile con el comando anterior pero modifque tabla.c de modo que no incluya  conversion.h, copie el resultado y coméntelo.*** 

Modificando el archivo tabla.h, comentándolo para que no incluya conversion.h //#include "conversion.h"

Corremos el comando del punto anterior y obtenemos:

tabla.c: In function 'impresion': tabla.c:16:29: warning: implicit declaration of function 'conversion' [-Wimplicit-function-declaration] 16 | numero_convertido = conversion(inicio); |

Esto genera una advertencia sobre posibles problemas durante la compilacion y ejecucion del programa.
   
***3. De un comando que compile todos los fuentes menos tabla.c, ejecútelo, muestre el  resultado y coméntelo.***

gcc main.c conversion.c -o convertirANudos

C:\Users\Admin\AppData\Local\Temp\cckR44NT.o:main.c:(.text+0x124): undefined reference to `impresion'
collect2.exe: error: ld returned 1 exit status

Main llama a la funcion impresion, pero esa funcion se encuentra en tabla.c. Como ese fuente no ha sido compilado, el linker no puede encontrar la definición de la función impresion y arroja un error.
   
***4. Copie el comando necesario para obtener conversion.i, el archivo ya preprocesado de  conversion.c***
    
gcc -E conversion.c -o conversion.i