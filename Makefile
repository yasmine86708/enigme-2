CC = gcc
CFLAGS = -g
LIBS = -lSDL2 -lSDL2_image -lSDL2_mixer -lm

game: main.o enigme2.o
	$(CC) main.o enigme2.o -o game $(LIBS)

main.o: main.c enigme2.h
	$(CC) -c main.c $(CFLAGS)

enigme2.o: enigme2.c enigme2.h
	$(CC) -c enigme2.c $(CFLAGS)

clean:
	rm -f *.o game
