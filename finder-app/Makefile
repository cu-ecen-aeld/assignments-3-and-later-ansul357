# Compiler setup: uses CROSS_COMPILE prefix if provided, otherwise defaults to native gcc
CC = $(CROSS_COMPILE)gcc
CFLAGS = -Wall -Werror -g
TARGET = writer
SRC = writer.c
OBJ = $(SRC:.c=.o)

# Default target: builds the writer executable
.PHONY: all
all: $(TARGET)

# Rule to link object files into the final executable
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Rule to compile .c source files into .o object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean target: removes binary and object files
.PHONY: clean
clean:
	rm -f $(TARGET) $(OBJ) *.o
