#include "MaxMonticulo.h"

void intercambio_elementos(tipoElementoMaxMonticulo *mh, tipoElementoMaxMonticulo *mp) {
    tipoElementoMaxMonticulo ma = *mh;
    *mh = *mp;
    *mp = ma;
}

void nuevoMaxMonticulo(tipoMaxMonticulo* m, int n){

	if (n <= 0) {
        m->array = NULL;
        m->pos = 0;
        m->k = 0;
        return;
    }

	m -> k = n;
	m -> pos  = 0;
	m -> array = (tipoElementoMaxMonticulo *) malloc(n * sizeof(tipoElementoMaxMonticulo));
	if ( m->array == NULL){
		m -> k = 0;
	}
}

void hundirMaxMonticulo(tipoMaxMonticulo* m, int aux) {

    while (1) {
        int izq = 2 * aux + 1;
        int der = 2 * aux + 2;
        int mayor = aux;

        if (izq < m->pos && m->array[izq].distancia > m->array[mayor].distancia) {
            mayor = izq;
        }
        if (der < m->pos && m->array[der].distancia > m->array[mayor].distancia) {
            mayor = der;
        }
        if (mayor == aux) {
            break; 
        }

        intercambio_elementos(&m->array[aux], &m->array[mayor]);
        aux = mayor;
    }
}

void insertarMaxMonticulo(tipoMaxMonticulo* m, tipoElementoMaxMonticulo d){

	if(m == NULL|| m -> array == NULL || m -> k <= 0){

		printf("Error, no existe el montículo en el cual organizar las distancias\n");
		return;
	}

	else{

		if (m->pos < m -> k){

			m -> array[m->pos] = d;
			m-> pos ++;

			if (estaLleno(*m)){

				for( int i = (m -> k/2) - 1 ; i >= 0; i--){
					hundirMaxMonticulo(m,i);
				}
			}

		}


		else if (d.distancia < m -> array[0].distancia) {

			m -> array[0] = d;
			hundirMaxMonticulo(m,0);
		}


	}
}

bool estaLleno(tipoMaxMonticulo m){

	return (m.pos == m.k);
}

void liberarMaxMonticulo(tipoMaxMonticulo* m) {

    free(m->array);
    m->array = NULL;
    m->pos = 0;
    m->k = 0;
}


