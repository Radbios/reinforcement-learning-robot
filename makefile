CC := gcc

CFLAGS := -Wall -Wextra -I/usr/local/include
LDFLAGS := -L/usr/local/lib
LDLIBS := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

TARGET := build/program
OBJECTS := build/main.o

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
