CC      = gcc
CFLAGS  = -Wall -Wextra -O2 -Iinclude -fsanitize=address
SRCS    = $(wildcard src/*.c src/builtins/*.c)
OBJS    = $(SRCS:.c=.o)
TARGET  = shone

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

clean:
	rm -f $(OBJS) $(TARGET)

format:
	find src include -name '*.c' -o -name '*.h' | xargs clang-format -i
