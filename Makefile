CC = gcc
CFLAGS = -Iinclude
TARGET = bin/program

$(shell mkdir -p obj bin)

SRC = src/main.c src/company.c
OBJ = obj/main.o obj/company.o

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

obj/main.o: src/main.c include/company.h
	$(CC) $(CFLAGS) -c src/main.c -o obj/main.o

obj/company.o: src/company.c include/company.h
	$(CC) $(CFLAGS) -c src/company.c -o obj/company.o

clean:
	rm -f obj/*.o bin/*

run: $(TARGET)
	./$(TARGET)