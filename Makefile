CC = gcc
CFLAGS = -Wall -Wextra -O2

TARGET = file-hider

SRC = main.c file_hider.c
OBJ = main.o file_hider.o

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET)

main.o: main.c file_hider.h
	$(CC) $(CFLAGS) -c main.c

file_hider.o: file_hider.c file_hider.h
	$(CC) $(CFLAGS) -c file_hider.c

clean:
	rm -f $(OBJ) $(TARGET)
