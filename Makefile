program: main.o definitions.o
	gcc main.o definitions.o -o program

main.o: main.c header.h
	gcc -c main.c

definitions.o: definitions.c header.h
	gcc -c definitions.c

clean:
	rm -f *.o program
