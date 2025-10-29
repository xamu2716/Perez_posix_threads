/**************************************************************
* Fecha: 28/10/2025
* Autor: Xamuel Perez
* Materia: Sistemas operativos
* Tema: Verificacion con mutex lock unlock
*************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

pthread_t tid[3];
int counter;

void* compute(void *arg) {
    unsigned long i = 0;

    counter += 1;
    printf("\n Job %d has started\n", counter);

    for (i = 0; i < (0xFFFFFFF); i++);

    printf("\n Job %d has finished\n", counter);

    return NULL;
}

int main(void) {
    int i = 0;
    int error;

    while (i < 3) {
        error = pthread_create(&(tid[i]), NULL, &compute, NULL);
        if (error != 0)
            printf("\nThread can't be created : [%s]", strerror(error));
        i++;
    }

    pthread_join(tid[0], NULL);
    pthread_join(tid[1], NULL);
    pthread_join(tid[2], NULL);  //se corrigio el indice ya que estaba con el indice 3 y no existia

    return 0;
}

