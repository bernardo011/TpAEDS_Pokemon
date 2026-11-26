CC = gcc
CFLAGS = -Wall -Wextra -g

TARGET = programa

SRCS = main.c \
       sources/PokeCenter.c \
       sources/PokeLista.c \
       sources/Pokemon.c \

OBJS = $(SRCS:.c=.o)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	del /f /q sources\*.o $(TARGET)

run: $(TARGET)
	$(TARGET)

.PHONY: clean run
