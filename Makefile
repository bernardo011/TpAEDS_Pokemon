CC = gcc
CFLAGS = -Wall -Wextra -g -D__USE_MINGW_ANSI_STDIO=1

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
