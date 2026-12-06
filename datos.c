#include <stdio.h>
#include <stdlib.h> 
#include <math.h>
#include <string.h>
#include "datos.h"
/**sobre el dataset:
 * 16 columnas en total (de la 0 a la 15): 8 numericas y 8 que no se normalizan
 * (6 de texto, el ID del estudiante y la clase Burnout_Risk_Level)
*/

///el csv tiene columnas tanto numericas como textuales, por tanto hay que diferenciar
int obtener_indice_numerico(int col_idx) {
    switch (col_idx) {
        case 3:  return 0;
        case 4:  return 1; 
        case 7:  return 2; 
        case 9:  return 3; 
        case 10: return 4; 
        case 12: return 5; 
        case 13: return 6; 
        case 14: return 7; 
        default: return -1; 
    }
}
///recorremos todo el dataset
void maximos_y_minimos(float atrib[NUM_ATRIB][2]){

    FILE* f = fopen("dataset.csv","r");
    if (f == NULL){
        printf("¡¡Error!! no se pudo abrir el fichero\n");
        exit(1);
    }
    char str[MAX_LINE];
    
    fgets(str, sizeof(str), f); ///se salta la primera linea(la cabecera)
    for(int i = 0; i < NUM_ATRIB; i++){
        atrib[i][0] = 0; 
        atrib[i][1] = 0;
    }
    bool inicializado[NUM_ATRIB] ={false};
	
    while(fgets(str,sizeof(str),f) != NULL){ ///leemos a los estudiantes

        int col = 0;
        char* line = strtok(str,",");
        while (line != NULL){
            int num_indx = obtener_indice_numerico(col);
            if (num_indx != -1){ ///solo columnas numericas
                float valor = atof(line); ///texto -> numero
                if(!inicializado[num_indx]){
                    atrib[num_indx][0] = valor;
                    atrib[num_indx][1] = valor;
                    inicializado[num_indx] = true;
                }
                else{
                    if (valor > atrib[num_indx][0]){
                        atrib[num_indx][0] = valor; ///nuevo maximo
                    }
                    if (valor < atrib[num_indx][1]){
                        atrib[num_indx][1] = valor;  ///nuevo minimo
                    }
                }
            }
            line = strtok(NULL, ",");
            col ++;
        }
    }
    fclose(f);
}

/// Recorremos todas las columnas, las numericas seran normalizadas y las textuales se copiara tal cual
void normalizar(float atrib[NUM_ATRIB][2]){ 

    FILE* f = fopen("dataset.csv", "r");
    FILE* h = fopen("normalizado.txt","w");
    if (f == NULL || h == NULL){ 
        printf("Error!! no se pudo abrir el fichero\n");
        exit(1);
    }
    char str[MAX_LINE];
    fgets(str, sizeof(str), f); 
    fputs(str,h);
    while(fgets(str,sizeof(str),f) != NULL){
        str[strcspn(str, "\r\n")] = 0;  ///quitamos el salto de linea del final
        int col = 0;
        char* line = strtok(str,","); 
        while (line != NULL){  ///recorremos las columnas del estudiante

            int num_indx = obtener_indice_numerico(col);
            if ( num_indx != -1){ ///columna numerica: se normaliza
                float valor = atof(line);
                float min_val = atrib[num_indx][1];
                float max_val = atrib[num_indx][0];
                float norm = max_val - min_val;

                if (norm == 0){ ///max = min -> evitamos dividir entre 0
                    norm = 0;
                }
                else{
                    norm = (valor - min_val)/(max_val - min_val); ///formula de normalizacion
                }

                if (num_indx == 4){
                    fprintf(h, "%.2f", norm);
                }

                else{
                    fprintf(h, "%.3f", norm);
                }
            }
            else{
                fprintf(h, "%s", line);
            }

            line = strtok(NULL, ","); /// cogemos la siguiente columna (con strtok quitamos las comas)
            if (line != NULL){ ///ponemos coma SOLO si hay otra columna detras
                fprintf(h, ",");
            }
            col++;
        }
        fprintf(h,"\n");  ///fin del estudiante: salto de linea
    }
    fclose(f);
    fclose(h);
}
///distancia euclidea entre dos estudiantes: cuanto mas peque, mas se parecen
float distancia(student a, student b){
    float d = 0;    
    ///atributos numericos
    d += pow(a.pre_GPA - b.pre_GPA,2);
    d += pow(a.post_GPA - b.post_GPA,2);
    d += pow(a.gen_ai_hours - b.gen_ai_hours,2);
    d += pow(a.trad_study_hours - b.trad_study_hours,2);
    d += pow(a.perc_ai_dep - b.perc_ai_dep,2);
    d += pow(a.tool_div - b.tool_div,2);
    d += pow(a.anx_lvl - b.anx_lvl,2);
    d += pow(a.skill_ret - b.skill_ret,2);

    ///atributos categoricos
    d += (strcmp(a.major, b.major)!= 0);
    d += (strcmp(a.c_year, b.c_year)!= 0);
    d += (strcmp(a.prim_use_case, b.prim_use_case)!= 0);
    d += (strcmp(a.prompt_eng_skill, b.prompt_eng_skill)!= 0);
    d += (strcmp(a.inst_policy,b.inst_policy)!= 0);
    ///burn_risk NO se compara porque es la clase que queremos predecir
    d += (a.paid_sub != b.paid_sub);
    return sqrt(d);


}

///aqui leemos el noramllizado.txt y convertimos cada linea en un estudiante de la lista enlazada
student* cargar_lista(int max, int* n){
	///paso1: abro fichero y salto cabecera
    FILE* f = fopen("normalizado.txt","r");
    if (f == NULL){
        printf("Error!! no se pudo abrir normalizado.txt\n");
        exit(1);
    }
    char str[MAX_LINE];
    fgets(str, sizeof(str), f); //ignorar la cabecera
	///paso2: preparo la lista vacia
    student* lista = NULL; //primer estudiante
    student* ultimo = NULL; //ultimo, para insertar al final en O(1)
    *n = 0;
	///paso3: leo estudiantes uno a uno
    while (*n < max && fgets(str, sizeof(str), f) != NULL){
        str[strcspn(str, "\r\n")] = 0;

        ///separo las 16 columnas de la linea
        char* campo[16];
        int col = 0;
        char* line = strtok(str, ",");
        while (line != NULL && col < 16){
            campo[col] = line;
            col++;
            line = strtok(NULL, ",");
        }
        if (col < 16) continue; //linea incompleta: la salto

        student* e = (student*) malloc(sizeof(student));
        if (e == NULL){
            printf("Error: sin memoria\n");
            exit(1);
        }
        e->flag = 0;
        e->sig = NULL;
        ///columna 0 (Student_ID) no se usa
        strcpy(e->major, campo[1]);
        strcpy(e->c_year, campo[2]);
        e->pre_GPA = atof(campo[3]);
        e->gen_ai_hours = atof(campo[4]);
        strcpy(e->prim_use_case, campo[5]);
        strcpy(e->prompt_eng_skill, campo[6]);
        e->tool_div = atof(campo[7]);
        e->paid_sub = (strcmp(campo[8], "True") == 0);
        e->trad_study_hours = atof(campo[9]);
        e->perc_ai_dep = atof(campo[10]);
        strcpy(e->inst_policy, campo[11]);
        e->anx_lvl = atof(campo[12]);
        e->post_GPA = atof(campo[13]);
        e->skill_ret = atof(campo[14]);
        strcpy(e->burn_risk, campo[15]); //la clase

        ///inserto al final de la lista
        if (lista == NULL) lista = e;
        else ultimo->sig = e;
        ultimo = e;
        (*n)++;
    }
    ///paso 4: cierro fichero
    fclose(f);
    return lista;
}
///corta la lista tras los "primeros" estudiantes y dev el resto (entrenamiento / prueba)
student* partir_lista(student* lista, int primeros){
    student* p = lista;
    for (int i = 1; i < primeros && p != NULL; i++){
        p = p->sig;
    }
    if (p == NULL) return NULL;
    student* resto = p->sig;
    p->sig = NULL; //la primera parte termina aqui
    return resto;
}
///libera la memoria de todos los estudiantes de la lista
void liberar_lista(student* lista){
    while (lista != NULL){
        student* aux = lista->sig;
        free(lista);
        lista = aux;
    }
}
