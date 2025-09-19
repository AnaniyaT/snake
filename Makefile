# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -Wextra -g -Iinclude

# Source files
SRCS = src/main.c src/shapes.c src/game.c \
       src/snake.c src/linked_list.c

# Object files (map src/*.c -> build/*.o)
OBJS = $(SRCS:src/%.c=build/%.o)

# Output executable name
TARGET = snake

# Default rule
all: $(TARGET)

# Link the executable
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) -lncurses

# Compile .c to .o (into build/)
build/%.o: src/%.c
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up
clean:
	rm -rf build $(TARGET)
