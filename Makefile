CC=gcc
CFLAGS=-Wall -ggdb
DEPS=noeud.h terminal.h arbre.h debug.h lecture.h
EXEC=main
OBJ=main.o noeud.o terminal.o arbre.o lecture.o

all : $(EXEC)

%.o : %.c $(DEPS)
	$(CC) $(CFLAGS) -c $<

$(EXEC) : $(OBJ)
	$(CC) $(CFLAGS)  -o $@ $^

clean :
	rm -rf $(EXEC) *.o

run : 
	./$(EXEC)