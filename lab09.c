/*********************************************************************************************
 * Pontificia Universidad Javeriana
 *
 * Materia Sistemas Operativos
 * Docente: J. Corredor, PhD
 * Autor: Xamuel perez
 * Fecha: 28/10/2025
 * Tema: Posix para la creación de hilos concurrentes:
 *
 * Descripción:
 *   Lectura de un vector desde fichero y búsqueda paralela del máximo
 *   usando hilos POSIX. Cada hilo debe procesar un subintervalo y
 *   devolver su máximo parcial; el hilo principal combina los parciales.
 *********************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

struct argHilos{
        int inicio;     // índice inicial (inclusive) del subarray que procesa el hilo
        int fin;        // índice final (exclusive preferible) del subarray que procesa el hilo
        int *vector;    // puntero al array completo leído desde fichero
        int maxparcial; // lugar donde el hilo debe guardar su máximo local
};

typedef struct argHilos param_H;

void *buscarMax(void *parametro){
        param_H *argumentos = (param_H *)parametro;// casteo de void* a struct argHilos*
        argumentos->maxparcial = argumentos->vector[argumentos->inicio];// inicializar máximo parcial
        for(int i=0; i<argumentos->fin; i++){
                if(argumentos->vector[i] > argumentos->maxparcial) // actualizar máximo parcial si se encuentra un valor mayor
                        argumentos->maxparcial = argumentos->vector[i]; // actualización del máximo parcial
        }
        pthread_exit(0); // terminar hilo (retorno por pthread_exit)
        return NULL;     // retorno redundante
}

int main(int argc, char *argv[]) {
        FILE *fichero;
        int n, nhilos, i;
        int *vec;
        int ret, maximo;

        /* comprobar número de argumentos: se espera ./prog fichero nhilos */
        if (argc!=3) {
                fprintf(stderr, "Error en número de argumentos \n");
                exit(-1);
        }
        fichero = fopen(argv[1], "r"); // abrir fichero de entrada (argv[1])
        if (fichero == NULL) {
                perror("No se puede abrir fichero");
                exit(-2);
        }
        ret = fscanf(fichero, "%d", &n); // leer cantidad de elementos n
        if (ret !=1) {
                fprintf(stderr, "No se puede leer tamaño\n");
                exit(-3);
        }
        nhilos = atoi(argv[2]); // número de hilos solicitado (no validado aquí)
        vec = malloc(sizeof(int) * n); // reservar memoria para el vector
        for (i=0;i!=n;++i) {
                ret = fscanf(fichero, "%d", &vec[i]);
                if (ret !=1) {
                        fprintf(stderr, "No se puede leer elemento nro %d\n", i);
                        fclose(fichero);
                        free(vec);
                }
        }
        maximo = maximoValor(vec,n,nhilos); // llamar a función que debe crear hilos y devolver máximo (no definida aquí)
        printf("Máximo: %d\n", maximo); // imprimir resultado
        fclose(fichero); // cerrar fichero
        free(vec);       // liberar memoria
        return 0;
}


