/**************************************************************
* Fecha: 28/10/2025
* Autor: Xamuel Perez
* Materia: Sistemas operativos
* Tema: Verificacion con mutex lock unlock
* Descripción:
*   Programa de ejemplo que crea tres hilos que ejecutan una
*   tarea simulada y muestran mensajes de inicio/fin.
*************************************************************/
#include <stdio.h>    
#include <stdlib.h>   
#include <pthread.h>  
#include <string.h>   

pthread_t tid[3];    // Array de identificadores de hilos (3 hilos)
int counter;         // Contador compartido entre hilos (no protegido por mutex)

void* compute(void *arg) {
    unsigned long i = 0;                 // Variable para el bucle de trabajo simulado

    counter += 1;                        // Incrementar contador compartido (condición de carrera posible)
    printf("\n Job %d has started\n", counter); // Mostrar inicio del trabajo con número de job

    for (i = 0; i < (0xFFFFFFF); i++);   // Bucle de espera para simular trabajo (ocupado)

    printf("\n Job %d has finished\n", counter); // Mostrar finalización del trabajo

    return NULL;                         // Retornar NULL al hilo que finaliza
}

int main(void) {
    int i = 0;                           // Índice para crear hilos
    int error;                           // Código de error devuelto por pthread_create

    while (i < 3) {
        error = pthread_create(&(tid[i]), NULL, &compute, NULL); // Crear hilo i ejecutando compute
        if (error != 0)
            printf("\nThread can't be created : [%s]", strerror(error)); // Mostrar error si falla la creación
        i++;
    }

    pthread_join(tid[0], NULL);          // Esperar a que termine el hilo 0
    pthread_join(tid[1], NULL);          // Esperar a que termine el hilo 1
    pthread_join(tid[2], NULL);  //se corrigio el indice ya que estaba con el indice 3 y no existia
                                         // Esperar a que termine el hilo 2

    return 0;                            // Finalizar el programa exitosamente
}

