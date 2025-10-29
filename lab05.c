/**************************************************************
* Fecha: 28/10/2025
* Autor: Xamuel Perez
* Materia: Sistemas operativos
* Tema: Paralelización con pthreads — suma de cuadrados
* Descripción:
*   Programa de ejemplo que crea múltiples hilos para calcular
*   la suma de los cuadrados de una serie de enteros.
*   Atención: existe una condición de carrera sobre la variable
*   compartida 'acumulado' que se marca explícitamente como
*   (COMENTADO) en los puntos pertinentes.
*************************************************************/
#include <stdio.h>    
#include <stdlib.h>   
#include <stdint.h>   
#include <pthread.h>  

int acumulado = 0; // CONDICIÓN DE CARRERA (COMENTADO): variable compartida modificada por varios hilos sin protección

void *cuadrados(void *x) {
    
    int xi = (intptr_t)x;                         // Conversión segura de void* a int vía intptr_t
    acumulado += xi * xi;                         // CONDICIÓN DE CARRERA (COMENTADO): acceso concurrente no sincronizado a 'acumulado'
                                                  // Esto puede producir resultados incorrectos o no determinísticos.
    return NULL;  /* Retorno nulo para cumplir la firma de pthreads y evitar warnings */
}

int main(int argc, char *argv[]) {
    /* Se crean 20 hilos para paralelizar el cálculo */
    pthread_t hilos[20];                          // Array de identificadores de hilo

    for (int i = 0; i < 20; i++) {
        // Se lanza un hilo que calcula el cuadrado de (i+1) y lo acumula.
        pthread_create(&hilos[i], NULL, cuadrados, (void *)(intptr_t)(i + 1));
    }

    for (int i = 0; i < 20; i++) {
        void *resultado;
        // Esperar a que cada hilo termine antes de continuar.
        pthread_join(hilos[i], &resultado);
    }

    // Impresión del resultado final. Debido a la condición de carrera,
    // 'acumulado' puede no coincidir con la suma teórica de los cuadrados.
    printf("Sumas cuadradas = %d\n", acumulado);

    return 0;
}

