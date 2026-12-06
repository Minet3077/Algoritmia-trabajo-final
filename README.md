# Trabajo final K-NN — Algoritmia

Programa en C que predice el **riesgo de burnout** (agotamiento) de estudiantes universitarios a partir de sus hábitos de estudio y de su uso de la inteligencia artificial, usando el algoritmo **K-NN** (K vecinos más cercanos) y el algoritmo de limpieza de datos de **Wilson**.

## Autores
- Eddy Quinto
- Guillermo Laorden
- Minerva Maldonado
  
## Presentación
[Ver presentación en Canva](https://canva.link/2v38bfoi1zgl4xr)

## Dataset
- **Fichero:** `dataset.csv` — impacto de la IA en los estudiantes (50.000 estudiantes, 16 columnas).
- **Fuente:** [AI Impact on Students — Kaggle](https://www.kaggle.com/datasets/laveshjadon/ai-impact-on-students). El archivo original (`ai_student_impact_dataset.csv`) se ha renombrado a `dataset.csv` para simplificar.
- **Clase a predecir:** `Burnout_Risk_Level` (Low / Medium / High).
- **Atributos:** 8 numéricos (GPA, horas de IA, horas de estudio, ansiedad…) y 6 de texto (carrera, curso, política de la universidad…).
## Ficheros
```
main.c                          → arranca el programa
datos.h / datos.c               → leer y normalizar los datos, lista enlazada
MaxMonticulo.h / MaxMonticulo.c → guardar los K vecinos más cercanos
knn.h / knn.c                   → clasificar, evaluar y Wilson
Makefile                        → compilar
```

## Compilar y ejecutar
```
make          # compila (usa el Makefile)
./knn         # ejecuta
make clean    # borra los .o y el ejecutable
```
El CSV tiene que estar en la misma carpeta.

## Ejemplo de salida
```
Estudiantes cargados: 2000 (entrenamiento 1600, prueba 400)

K = 1
Ejemplo mas proximo: e = 994
Distancia minima = 0.957983
Prediccion: Medium (real: High)
Exito de la prediccion = False

K = 5 -> exactitud = 0.3925
          pred Low  pred Medium  pred High
Low             43           65         22
Medium          59           83         18
High            30           49         31

Wilson (K = 3)
Entrenamiento: antes 1600, despues 639 (eliminados 961)
```

## Decisiones de diseño

### Selección de datos (alternativa a la semilla)
En lugar de barajar con semilla, cogemos los 2.000 primeros estudiantes (`cargar_lista` con `MAX_EJEMPLOS`) y separamos 1.600 de entrenamiento y 400 de prueba (`partir_lista`), en el PASO 2 del `main`. Como el dataset ya viene desordenado, equivale a una muestra al azar. Las proporciones de clases lo demuestran:

| | Low | Medium | High |
|---|---|---|---|
| Dataset completo (50.000) | 32,7 % | 42,3 % | 25,0 % |
| Entrenamiento (1.600) | 31,6 % | 42,0 % | 26,4 % |
| Prueba (400) | 32,5 % | 40,0 % | 27,5 % |

Si el dataset estuviera ordenado (por ejemplo, todos los Low al principio), los 2.000 primeros serían casi todos de una clase y los porcentajes no coincidirían. En ese caso sí habría que barajar con semilla.

### ¿Por qué solo 2.000 estudiantes?
El dataset original tiene 50.000, pero K-NN y Wilson comparan cada estudiante con todos los demás, y el tiempo crece al cuadrado.
- **Ventaja:** el programa tarda ~1 segundo, así que se pueden hacer pruebas rápidas.
- **Desventaja:** se pierde información; con más estudiantes, K-NN tendría más vecinos donde elegir.

### Otras decisiones
- **Lista enlazada:** los estudiantes se guardan en una lista dinámica, que permite borrar fácilmente en Wilson.
- **Distancia:** euclídea; los numéricos se normalizan entre 0 y 1 y los de texto suman 0 si son iguales y 1 si son distintos. La clase no se usa en la distancia.
- **Montículo de máximos:** guarda solo los K vecinos más cercanos, sin ordenar a todos los estudiantes.
- **Empate en la votación:** gana la clase con el vecino más cercano.
- **Sin distancia 0:** al clasificar, un estudiante nunca se compara consigo mismo.

### Wilson
Limpia el **entrenamiento** quitando los ejemplos que confunden a K-NN (errores o casos raros). Está en la función `wilson` de `knn.c`:
1. **Marcar:** cada estudiante se clasifica con sus 3 vecinos; si dicen otra clase, `flag = 1`.
2. **Borrar:** al terminar de revisar a todos, se eliminan los marcados (así el orden no influye).

La prueba no se toca, para que la comparación antes/después sea justa.

## Resultados y conclusiones

### Matriz de confusión
Tabla 3×3 que cuenta aciertos y errores: cada fila es la clase **real** y cada columna la **predicha**. La diagonal son los aciertos; el resto, errores (p. ej. fila Low, columna Medium = era Low y se predijo Medium).

### Resultados
| | K = 1 | K = 5 |
|---|---|---|
| Sin Wilson | 39,0 % | 39,3 % |
| Con Wilson | 38,3 % | 40,0 % |

Wilson borra 961 de 1.600 estudiantes (60 %) y la exactitud casi no cambia: las clases están muy mezcladas.

### ¿Por qué la exactitud sale baja?
En la función `distancia`, los atributos numéricos (entre 0 y 1) suman poco, pero cada atributo de texto distinto suma 1 entero. Por eso los de texto pesan mucho más en la distancia, lo que puede explicar la exactitud baja (~40 %).
