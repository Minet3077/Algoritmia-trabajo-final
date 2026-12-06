#include <stdio.h>
#include <string.h>
#include "datos.h"
#include "knn.h"

#define MAX_EJEMPLOS 2000 ///con los 50.000 estudiantes, Wilson tardaria demasiado (coste cuadratico)
#define K 5               ///K para las pruebas con varios vecinos

//imprime la matriz de confusion como una tabla (filas = clase real, columnas = predicha)
void mostrar_matriz(int matriz[NUM_CLASES][NUM_CLASES]){
    char* nombres[NUM_CLASES] = {"Low", "Medium", "High"};
    printf("          pred Low  pred Medium  pred High\n");
    for (int i = 0; i < NUM_CLASES; i++){
        printf("%-8s %9d %12d %10d\n", nombres[i], matriz[i][0], matriz[i][1], matriz[i][2]);
    }
}

///clasifica un estudiante y muestra el resultado
void mostrar_ejemplo(student* lista, student* nuevo, int k){
    char pred[20];
    int indice;
    float dmin;
    clasificar(lista, nuevo, k, pred, &indice, &dmin);
    printf("K = %d\n", k);
    printf("Ejemplo mas proximo: e = %d\n", indice);
    printf("Distancia minima = %f\n", dmin);
    printf("Prediccion: %s (real: %s)\n", pred, nuevo->burn_risk);
    printf("Exito de la prediccion = %s\n\n", strcmp(pred, nuevo->burn_risk) == 0 ? "True" : "False");
}

int main(void){ 
	
	//PASO 1: calcular maximos y minimos y crear normalizado.txt
    float atrib[NUM_ATRIB][2]; 
    maximos_y_minimos(atrib);
    normalizar(atrib);
    
    
    //PASO 2: cargar los 2.000 primeros estudiantes y separar 80% entrenamiento / 20% prueba
    //(alternativa a barajar con semilla: el dataset ya viene desordenado, asi que equivale a coger al azar)
    int n;
    student* entrenamiento = cargar_lista(MAX_EJEMPLOS, &n); ///lee solo los 2.000 primeros
    int n_entr = n * 8 / 10; ///1.600 = el 80 %
    student* prueba = partir_lista(entrenamiento, n_entr);   ///corta: 1.600 entrenamiento / 400 prueba
    printf("Estudiantes cargados: %d (entrenamiento %d, prueba %d)\n\n", n, n_entr, n - n_entr);

    //PASO 3: clasificar un ejemplo con K=1 y con K (no puede salir distancia 0, NO se compara consigo mismo)
    printf(" ----------------Un ejemplo -----------------------------\n");
    mostrar_ejemplo(entrenamiento, entrenamiento, 1);
    mostrar_ejemplo(entrenamiento, entrenamiento, K);
    
    //PASO 4: exactitud y matriz de confusion sobre la prueba, SIN Wilson
    int matriz[NUM_CLASES][NUM_CLASES];
    int ks[2] = {1, K};
    printf("------------Exactitud en prueba (sin Wilson)---------------\n");
    for (int t = 0; t < 2; t++){
        float exac = evaluar(entrenamiento, prueba, ks[t], matriz);
        printf("K = %d -> exactitud = %.4f\n", ks[t], exac);
        mostrar_matriz(matriz);
        printf("\n");
    }

    //PASO 5: aplicar WILSON solo al entrenamiento
    int borrados = wilson(&entrenamiento, 3);
    printf("-------------------------Wilson (K = 3)--------------------\n");
    printf("Entrenamiento: antes %d, despues %d (eliminados %d)\n\n", n_entr, n_entr - borrados, borrados);
    
    //PASO 6: volver a medir la exactitud, ahora con el entrenamiento limpio
    printf("------------Exactitud en prueba (con Wilson) ------------------\n");
    for (int t = 0; t < 2; t++){
        float exac = evaluar(entrenamiento, prueba, ks[t], matriz);
        printf("K = %d -> exactitud = %.4f\n", ks[t], exac);
        mostrar_matriz(matriz);
        printf("\n");
    }
    
    //PASO 7: se libera memoria
    liberar_lista(entrenamiento);
    liberar_lista(prueba);
    return 0;
}
