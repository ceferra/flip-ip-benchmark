
OBJS = main.o proaux.o sintax.o criter.o narrinv.o crg.o unific.o narrow.o ob.o       backg.o
FLAGS = -g -ansi -pedantic -Wall -O3


flip: $(OBJS)
	gcc $(FLAGS)  -o flip $(OBJS) -lm

main.o: main.c const.h estruc.h glovar.h getopt.h
	gcc $(FLAGS) -c main.c

proaux.o: proaux.c const.h estruc.h glovar.h
	gcc $(FLAGS) -c proaux.c

sintax.o: sintax.c const.h estruc.h glovar.h proaux.h
	gcc $(FLAGS) -c sintax.c

crg.o: crg.c const.h estruc.h glovar.h proaux.h
	gcc $(FLAGS) -c crg.c

narrinv.o: narrinv.c const.h estruc.h glovar.h proaux.h
	gcc $(FLAGS) -c narrinv.c

backg.o: backg.c const.h estruc.h glovar.h proaux.h
	gcc $(FLAGS) -c backg.c

criter.o: criter.c const.h estruc.h glovar.h proaux.h
	gcc $(FLAGS) -c criter.c 
#gcc $(FLAGS) -c criter.c -lm

unific.o: unific.c const.h estruc.h glovar.h proaux.h
	gcc $(FLAGS) -c unific.c

narrow.o: narrow.c const.h estruc.h glovar.h proaux.h unific.h
	gcc $(FLAGS) -c narrow.c

ob.o: ob.c const.h estruc.h glovar.h proaux.h unific.h narrow.h
	gcc $(FLAGS) -c ob.c

clean:
	rm *.o

