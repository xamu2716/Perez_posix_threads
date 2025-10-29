/**************************************************************
* Fecha: 28/10/2025
* Autor: Xamuel Perez
* Materia: Sistemas operativos
* Tema: HIlos con API POSIX
* Descripción:
*   Programa de ejemplo que crea NTHREADS hilos POSIX. Cada hilo
*   imprime su número y el ID del hilo y luego incrementa un
*   contador global protegido por un mutex.
*************************************************************/
#include <stdio.h>     
#include <stdlib.h> 
#include <pthread.h>    

#define NTHREADS 10                     // Número de hilos a crear
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER; // Mutex para proteger 'counter'
int counter = 0;                         // Contador compartido por los hilos

void *thread_function(void *arg) {
    int i = *(int *)(arg);               // Obtener el número de hilo desde el argumento (cast de void* a int*)
    printf("Thread number: %d | Thread ID %ld\n", i, pthread_self()); // Mostrar número e ID del hilo
    pthread_mutex_lock(&mutex1);         // Bloquear el mutex antes de modificar 'counter'
    counter++;                           // Incrementar el contador compartido
    pthread_mutex_unlock(&mutex1);       // Desbloquear el mutex después de la modificación
}

void main() {
    pthread_t thread_id[NTHREADS];       // Array para almacenar los IDs de los hilos
    int i, j;                            // Variables de control

    for(i = 0; i < NTHREADS; i++)
    {
        pthread_create(&thread_id[i], NULL, thread_function, &i); // Crear hilo i, pasando la dirección de i
    }

    printf("Final counter value: %d\n", counter); // Mostrar el valor final de 'counter'
}

