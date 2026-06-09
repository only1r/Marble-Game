CC = gcc
CFLAGS = -I ~/include
LDFLAGS =  -L /home/pi/lib -lsense   -lm

OBJS = main.o input.o output.o
TARGET = marble_maze

all: marble_maze

marble_maze: main.o input.o output.o
	$(CC) $(CFLAGS) -o marble_maze main.o input.o output.o $(LDFLAGS)

main.o: main.c project.h
	$(CC) $(CFLAGS) -c main.c

input.o: input.c project.h
	$(CC) $(CFLAGS) -c input.c

output.o: output.c project.h
	$(CC) $(CFLAGS) -c output.c

run: marble_maze
	./marble_maze

clean:
	rm -f *.o marble_maze
