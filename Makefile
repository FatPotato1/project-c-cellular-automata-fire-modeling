CC = gcc
CFLAGS = -Wall

all: automata.o grid.o 
	$(CC) $(CFLAGS) automata.o grid.o -o automata.out

%.o : %.c grid.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm *.o automata.out
