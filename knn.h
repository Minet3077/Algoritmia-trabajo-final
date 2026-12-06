#ifndef KNN_H 
#define KNN_H

#include "datos.h"

//clasifica "nuevo" con sus k vecinos mas cercanos de la lista (sin compararse consigo mismo)
//devuelve la clase ganadora, la posicion del vecino mas cercano y su distancia
void clasificar(student* lista, student* nuevo, int k, char clase_predicha[20], int* indice_cercano, float* dist_min);

#define NUM_CLASES 3 //Low, Medium, High

//posicion de cada clase en la matriz de confusion (0 Low, 1 Medium, 2 High)
int indice_clase(char* clase);

//clasifica cada estudiante de "prueba" con los de "entrenamiento" y rellena la matriz de confusion. Devuelve la exactitud
float evaluar(student* entrenamiento, student* prueba, int k, int matriz[NUM_CLASES][NUM_CLASES]);

//algoritmo de Wilson: 1) marca los que sus k vecinos clasifican mal, 2) los borra. Devuelve cuantos borra
int wilson(student** lista, int k);

#endif
