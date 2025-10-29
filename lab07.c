/**************************************************************
*Fecha: 28/10/2025
*Autor: Xamuel Perez
*Materia: Sistemas operativos
*Tema: hilos con api posix
*Variables de condicion y exclusion mutua
*************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>
#include <stdbool.h>

pthread_cond_t var_cond = PTHREAD_COND_INITIALIZER;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int valor = 100;
bool notificar = false;

void *reportar(void *nousado) {
/*
    pthread_mutex_lock(&mutex);
    while (!notificar) {
        pthread_cond_wait(&var_cond, &mutex);
    }
*/
    printf("El valor es: %d\n", valor);
/*
    pthread_mutex_unlock(&mutex);
*/
    return NULL;  /* Nada que retornar; se previene la advertencia <warning> */
}

void *asignar(void *nousado) {
    valor = 20;
/*
    pthread_mutex_lock(&mutex);
    notificar = true;
    pthread_cond_signal(&var_cond);
    pthread_mutex_unlock(&mutex);
*/
    return NULL;  /* Nada que retornar; se previene la advertencia <warning> */
}

int main(int argc, char *argv[]) {
    pthread_t reporte, asigne;

    pthread_create(&reporte, NULL, reportar, NULL);
    pthread_create(&asigne, NULL, asignar, NULL);

    void *nousado;

    pthread_join(reporte, &nousado);
    pthread_join(asigne, &nousado);

    return 0;
}

