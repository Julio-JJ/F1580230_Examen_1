#include <stdio.h>

int main() {
    // Declaramos un arreglo de enteros con 15 elementos
    // e inicializamos todos sus elementos con el valor 0
    int arreglo[15] = {0};
    int i, j;        // variables para los bucles
    int divisores;   // contador de divisores de cada numero

    // ----- INGRESO DE DATOS -----
    // Usamos scanf() dentro de un for para pedir los 15 valores
    for (i = 0; i < 15; i++) {
        printf("Ingrese el valor del elemento %d: ", i + 1);
        scanf("%d", &arreglo[i]); // & envia la direccion de memoria del elemento
    }

    // ----- IMPRIMIR EL ARREGLO -----
    printf("\nEl arreglo es:\n");
    for (i = 0; i < 15; i++) {
        printf("%d ", arreglo[i]);
    }
    printf("\n");

    // ----- CLASIFICACION DE CADA NUMERO -----
    for (i = 0; i < 15; i++) {
        divisores = 0; // Contador

        // Contamos los divisores 
        for (j = 1; j <= arreglo[i]; j++) {
            if (arreglo[i] % j == 0) { // si el residuo es 0, j es divisor
                divisores++;
            }
        }

        // Imprimimos 
        printf("%d -> %d divisores -> ", arreglo[i], divisores);

        // Clasificamos segun las reglas del enunciado
        if (arreglo[i] == 1) {
            printf("No es primo ni compuesto\n"); // caso especial
        } else if (divisores == 2) {
            printf("Primo\n");     // exactamente 2 divisores
        } else if (divisores == 4) {
            printf("Semiprimo\n"); // exactamente 4 divisores
        } else {
            printf("Compuesto\n"); // mas de 2 divisores y no semiprimo
        }
    }

    return 0;
}