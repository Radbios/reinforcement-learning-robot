CC := gcc

CFLAGS := -Wall -Wextra -I/usr/local/include -Iincludes
LDFLAGS := -L/usr/local/lib
LDLIBS := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

TARGET := build/program
SOURCES := $(wildcard src/*.c)
OBJECTS := $(SOURCES:src/%.c=build/%.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS) $(LDLIBS)

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build

.PHONY: all run clean
