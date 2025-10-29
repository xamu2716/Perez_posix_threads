/**************************************************************
*Fecha: 28/10/2025
*Autor: Xamuel Perez
*Materia: Sistemas operativos
*Tema: supones que xx es altamente costosa en terminos de 
       calculo computacional. SE desea calcular la suma de los 
       cuadrados de una cantidad de numreos. se desea aplicar 
       la "paralelizacion" del calculo de la sumatoria de los
       cuadrados en cada hilo usando hilos
*************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>

int acumulado = 0;
pthread_mutex_t acumuladoMutex= PTHREAD_MUTEX_INITIALIZER;

void *cuadrados(void *x) {
    int xi = (intptr_t)x;
    pthread_mutex_lock(&acumuladoMutex);
    acumulado += xi * xi;
    pthread_mutex_unlock(&acumuladoMutex);
    return NULL;  /* Había que retornar; se prevenía la advertencia "warning" */
}

int main(int argc, char *argv[]) {
    /* Se crean 20 hilos, inicializamos */
    pthread_t hilos[20];

    for (int i = 0; i < 20; i++) {
        pthread_create(&hilos[i], NULL, cuadrados, (void *)(intptr_t)(i + 1));
    }

    for (int i = 0; i < 20; i++) {
        void *resultado;
        pthread_join(hilos[i], &resultado);
    }

    printf("Sumas cuadradas = %d\n", acumulado);

    return 0;
}

