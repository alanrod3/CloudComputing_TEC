#include <iostream>
#include <omp.h>

// Declaración de constantes
#define N 100000      // Cantidad de elementos a manejar en los arreglos
#define chunk 1000   // Tamaño de los pedazos (chunks) para cada hilo
#define mostrar 10  // Cantidad de datos a imprimir para comprobar resultados

// Función para imprimir el arreglo
void imprimeArreglo(float *d);

int main() {
    std::cout << "Sumando Arreglos en Paralelo!\n";
    
    float a[N], b[N], c[N];
    int i;

    // Inicialización de los arreglos con un cálculo sencillo
    for (i = 0; i < N; i++) {
        a[i] = i * 10;           
        b[i] = (i + 3) * 3.7;   
    }

    int pedazos = chunk; 

    // 'for' paralelo a través de OpenMP
    // #pragma omp parallel for: Indica que el ciclo se ejecutará en paralelo
    // shared: Los arreglos y 'pedazos' están en memoria compartida para todos los hilos
    // private(i): La variable i es privada para que cada hilo tenga su propio contador
    // schedule(static, pedazos): Planificación estática con el tamaño de pedazo definido
    #pragma omp parallel for \
        shared(a, b, c, pedazos) private(i) \
        schedule(static, pedazos)
    for (i = 0; i < N; i++) {
        c[i] = a[i] + b[i];
    }

    //  Impresión de arreglos para comprobar la suma
    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo a: " << std::endl;
    imprimeArreglo(a); // Llamada a la función de impresión

    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo b: " << std::endl;
    imprimeArreglo(b); // Comprobación del arreglo b

    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo c: " << std::endl;
    imprimeArreglo(c); // Comprobación del resultado final en c

    return 0;
}

// Implementación de la función imprimeArreglo
void imprimeArreglo(float *d) {
    for (int x = 0; x < mostrar; x++) {
        std::cout << d[x] << " - "; 
    }
    std::cout << std::endl;
}