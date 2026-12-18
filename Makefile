NAME = C2WEB

CC = clang++
CFLAGS = -Iinclude -Wall -Wextra -Werror

SRC = $(wildcard src/*.cpp)
OBJ = $(patsubst src/%.cpp, build/%.o,$(SRC))

TARGET = build/$(NAME)

all: $(TARGET)

run:
	./$(TARGET)

$(TARGET): $(OBJ)
	mkdir -p build
	$(CC) $(OBJ) -o $(TARGET)

build/%.o: src/%.cpp
	mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build

.PHONY: all clean