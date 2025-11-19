CC = gcc
CFLAGS = -I include -Wall -g
SRC = src/main.c src/towers.c src/disc.c src/game.c
LDFLAGS = -lncurses
OBJ = $(SRC:.c=.o)
TARGET = towersofhanoi

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(LDFLAGS)

clean:
	rm -f $(OBJ) $(TARGET)

run:
	./$(TARGET)

