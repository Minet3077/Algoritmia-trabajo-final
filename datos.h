#ifndef DATOS_H 
#define DATOS_H

#include <stdbool.h>

#define MAX_LINE 1024 ///longitud maxima de una linea del CSV
#define NUM_ATRIB 8   ///numero de columnas numericas

//un estudiante del dataset (nodo de la lista enlazada)
typedef struct std{
    int flag; //1 si Wilson lo marca para borrar
    float pre_GPA,post_GPA,gen_ai_hours,trad_study_hours,perc_ai_dep,tool_div,anx_lvl,skill_ret; //numericos
    char major[30],c_year[20],prim_use_case[40],prompt_eng_skill[20],inst_policy[30],burn_risk[20]; //texto (burn_risk es la clase)
    bool paid_sub;
    struct std* sig; //siguiente estudiante de la lista
} student;
//dice en que posicion de atrib va cada columna numerica del CSV (-1 si es de texto)
int obtener_indice_numerico(int col_idx);

//recorre el dataset y guarda el maximo [0] y el minimo [1] de cada columna numerica
void maximos_y_minimos(float atrib[NUM_ATRIB][2]);

//crea normalizado.txt con las columnas numericas entre 0 y 1 (las de texto se copian tal cual)
void normalizar(float atrib[NUM_ATRIB][2]);

//distancia euclidea entre dos estudiantes (sin la clase): cuanto mas pequena, mas se parecen
float distancia(student a, student b);

//lee normalizado.txt y mete hasta "max" estudiantes en una lista enlazada (en n devuelve cuantos)
student* cargar_lista(int max, int* n);

//corta la lista tras los "primeros" estudiantes y devuelve el resto (entrenamiento / prueba)
student* partir_lista(student* lista, int primeros);

//libera la memoria de todos los estudiantes de la lista
void liberar_lista(student* lista);

#endif
