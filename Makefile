CC = gcc
CFLAGS = -Wall -std=c99 -Iinclude 
LDFLAGS = -Llib -lraylib -lgdi32 -lwinmm -mwindows

SRC = main.c
OUT = main.exe

all:
	$(CC) $(SRC) -o $(OUT) $(CFLAGS) $(LDFLAGS)

run: all
	./$(OUT)

clean:
	del $(OUT)