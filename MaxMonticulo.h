#ifndef MAXMONTICULO_H 
#define MAXMONTICULO_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "datos.h" ///para poder usar student

//cada elemento guarda la distancia y el estudiante vecino (para saber su clase al votar)
typedef struct{
	float distancia;
	student* est;
}tipoElementoMaxMonticulo;

//monticulo de maximos que guarda los k vecinos mas cercanos (arriba del todo, el mas lejano de ellos)
typedef struct tMM{
	tipoElementoMaxMonticulo* array; //los elementos
	int pos; //cuantos hay ahora
	int k;   //cuantos caben como maximo
}tipoMaxMonticulo;

//crea un monticulo vacio con sitio para n elementos
void nuevoMaxMonticulo(tipoMaxMonticulo* , int );

//baja un elemento hasta su sitio para que el mayor quede arriba
void hundirMaxMonticulo(tipoMaxMonticulo* , int ) ;

//mete un vecino: si no esta lleno lo anade; si esta lleno, solo entra si esta mas cerca que el mas lejano
void insertarMaxMonticulo(tipoMaxMonticulo* , tipoElementoMaxMonticulo );

//devuelve true si ya tiene k elementos
bool estaLleno(tipoMaxMonticulo );

//libera la memoria del monticulo
void liberarMaxMonticulo(tipoMaxMonticulo* );

#endif
