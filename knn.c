#include <stdio.h>
#include <string.h>
#include "knn.h"
#include "MaxMonticulo.h"
#define MAX_CLASES 10

void clasificar(student* lista, student* nuevo, int k, char clase_predicha[20], int* indice_cercano, float* dist_min){
	
	//PASO 1: calcula lo lejos que esta cada estudiante del nuevo y se queda con los K mas cercanos
    tipoMaxMonticulo m;
    nuevoMaxMonticulo(&m, k); 
    *dist_min = -1; ///-1 = todavia no hay vecino mas cercano
    *indice_cercano = -1;
    int i = 0;
    for (student* p = lista; p != NULL; p = p->sig){ 
        if (p != nuevo){  ///no se compara consigo mismo (EVITA DISTANCIA 0)
            tipoElementoMaxMonticulo e;
            e.distancia = distancia(*p, *nuevo);
            e.est = p;
            insertarMaxMonticulo(&m, e); ///el monticulo se queda solo con los k mas cercanos

            if (*dist_min < 0 || e.distancia < *dist_min){ ///nuevo vecino mas cercano de todos
                *dist_min = e.distancia;
                *indice_cercano = i;
            }
        }
        i++;
    }
    
    
    //PASO 2: votacion->cuenta cuantos de los K vecinos son de cada clase
    char clases[MAX_CLASES][20];
    int votos[MAX_CLASES];       
    float mas_cerca[MAX_CLASES]; ///vecino mas cercano de cada clase (para desempatar)
    int num_clases = 0;

    for (int j = 0; j < m.pos; j++){
        tipoElementoMaxMonticulo e = m.array[j];
        char* clase = e.est->burn_risk;

        int c = 0;
        while (c < num_clases && strcmp(clases[c], clase) != 0){ ///busco si la clase ya ha salido
            c++;
        }
        if (c == num_clases){  ///clase nueva: la apunto
            strcpy(clases[c], clase);
            votos[c] = 0;
            mas_cerca[c] = e.distancia;
            num_clases++;
        }
        votos[c]++;
        if (e.distancia < mas_cerca[c]){
            mas_cerca[c] = e.distancia;
        }
    }
    
    
    //PASO 3: gana la clase con mas votos y si hay empate gana la que tiene el vecino mas cercano
    int ganadora = 0;
    for (int c = 1; c < num_clases; c++){
        if (votos[c] > votos[ganadora] ||
           (votos[c] == votos[ganadora] && mas_cerca[c] < mas_cerca[ganadora])){
            ganadora = c;
        }
    }
    strcpy(clase_predicha, clases[ganadora]);

    liberarMaxMonticulo(&m);
}

int indice_clase(char* clase){ ///posicion de cada clase en la matriz de confusion: 0 Low, 1 Medium, 2 High

    if (strcmp(clase, "Low") == 0) return 0;
    if (strcmp(clase, "Medium") == 0) return 1;
    return 2; 
}

float evaluar(student* entrenamiento, student* prueba, int k, int matriz[NUM_CLASES][NUM_CLASES]){
	//PASO 1: pongo la matriz de confusion a 0
    for (int i = 0; i < NUM_CLASES; i++)
        for (int j = 0; j < NUM_CLASES; j++)
            matriz[i][j] = 0;
            
	//PASO 2: clasifico cada estudiante de prueba y apunto si acierta en la matriz
    int aciertos = 0, total = 0;
    for (student* p = prueba; p != NULL; p = p->sig){
        char pred[20];
        int indice;
        float dmin;
        clasificar(entrenamiento, p, k, pred, &indice, &dmin);
        matriz[indice_clase(p->burn_risk)][indice_clase(pred)]++; //fila = real, columna = predicha
        if (strcmp(pred, p->burn_risk) == 0) aciertos++;
        total++;
    }
    
    //PASO 3: exactitud = aciertos / total
    return (float) aciertos / total;
}

int wilson(student** lista, int k){

    //PASO 1 (marcar): clasifico a cada estudiante con sus vecinos y marco los que fallan (no se borra nada todavia, asi el orden no influye)
    for (student* p = *lista; p != NULL; p = p->sig){
        char pred[20];
        int indice;
        float dmin;
        clasificar(*lista, p, k, pred, &indice, &dmin );
        p->flag = (strcmp(pred, p->burn_risk) != 0);  ///1 si sus vecinos dicen otra clase
    }

    //PASO 2 (borrar): recorro la lista y elimino los marcados
    int borrados = 0;
    student* anterior = NULL;
    student* p = *lista;
    while (p != NULL){
        student* siguiente = p->sig;
        if (p->flag){
            if (anterior == NULL) *lista = siguiente;  ///era el primero: la lista empieza en el siguiente
            else anterior->sig = siguiente;  ///el anterior se salta al borrado
            free(p);
            borrados++;
        }
        else{
            anterior = p;
        }
        p = siguiente;
    }
    return borrados;  ///cuantos se han eliminado
}
