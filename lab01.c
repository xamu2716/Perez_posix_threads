/**************************************************************
* Fecha: 28/10/2025
* Autor: Xamuel Perez
* Materia: Sistemas operativos
* Tema: Posix, implementacion de pthreads
* Descripción:
*   Programa de ejemplo que crea dos hilos POSIX. Cada hilo
*   imprime el mensaje recibido a través del parámetro void*.
*************************************************************/
#include <stdio.h>   
#include <stdlib.h>  
#include <pthread.h>  

void *print_message_function( void *ptr ) {
    char *message;                   // Variable para guardar el puntero a cadena
    message = (char *) ptr;          // Convertir void* a char*
    printf("%s \n", message);        // Imprimir la cadena recibida por el hilo
}

void main() {
    pthread_t thread1, thread2;      // Identificadores de los dos hilos
    char *message1 = "Thread 1";     // Mensaje pasado al hilo 1
    char *message2 = "Thread 2";     // Mensaje pasado al hilo 2
    int iret1, iret2;                // Códigos de retorno de pthread_create

    /* Create independent threads each of which will execute function */
    iret1 = pthread_create( &thread1, NULL, print_message_function, (void*) message1); // Crear hilo 1
    iret2 = pthread_create( &thread2, NULL, print_message_function, (void*) message2); // Crear hilo 2

    printf("Thread 1 returns: %d\n", iret1); // Mostrar código de retorno del hilo 1
    printf("Thread 2 returns: %d\n", iret2); // Mostrar código de retorno del hilo 2
    exit(0);                                 // Salir del programa
}

