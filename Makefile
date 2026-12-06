knn: main.o datos.o MaxMonticulo.o knn.o
	gcc main.o datos.o MaxMonticulo.o knn.o -o knn -lm

main.o: main.c datos.h knn.h
	gcc -Wall -Wextra -c main.c

datos.o: datos.c datos.h
	gcc -Wall -Wextra -c datos.c

MaxMonticulo.o: MaxMonticulo.c MaxMonticulo.h datos.h
	gcc -Wall -Wextra -c MaxMonticulo.c

knn.o: knn.c knn.h MaxMonticulo.h datos.h
	gcc -Wall -Wextra -c knn.c

clean:
	rm -f *.o knn
