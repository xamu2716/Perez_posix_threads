# 🚀 Perez_posix_threads

## 🌟 Introducción
Repositorio de prácticas de la materia Sistemas Operativos. Contiene ejercicios y retos sobre hilos POSIX (pthreads): creación de hilos, sincronización (mutex, condition variables), condiciones de carrera y ejemplos de corrección.

---

## 📋 Descripción
Cada archivo labXX.c es un ejercicio independiente. Resumen:

- lab01.c — Ejemplo mínimo: crear hilos e imprimir mensajes.  
- lab02.c — Crear N threads (problema: pasar &i a los hilos).  
- lab03.c — Mutex y pthread_cond para coordinar incremento de contador.  
- lab04.c — Tres hilos con trabajo simulado (condición de carrera sobre contador).  
- lab05.c — Suma de cuadrados (condición de carrera intencional).  
- lab06.c — Versión corregida de lab05 usando mutex.  
- lab07.c / lab08.c — Ejemplos con pthread_cond y mutex (espera y señalización).  
- lab09.c — Búsqueda paralela del máximo en un vector (divide trabajo entre hilos).

---

## 🛠️ Requisitos
- Linux  
- GCC con soporte pthreads  
- Conocimientos básicos de C y concurrencia

---

## ⚙️ Compilación (Make)
Usa el Makefile incluido. Desde la raíz del proyecto ejecuta:

```bash
make
```

Esto compila todos los ficheros .c del directorio en ejecutables con el mismo nombre (se usa la opción -pthread). Para compilar un ejercicio concreto:

```bash
make lab05
```

Limpiar ejecutables:

```bash
make clean
```

---

## ▶️ Ejecución
Ejecuta el binario correspondiente, p. ej.:

```bash
./lab01
./lab05
```


## 🧾 Buenas prácticas
- Comprobar retornos de pthread_create / pthread_join.  
- Liberar recursos: pthread_mutex_destroy / pthread_cond_destroy cuando corresponda.  
- Documentar dónde hay fallos intencionales; prueba y corrige paso a paso.

---

## 👨‍💻 Autor
**Xamuel Perez**  
📅 Fecha: 28/10/2025  
📚 Curso: Sistemas Operativos — Ejercicios POSIX threads
