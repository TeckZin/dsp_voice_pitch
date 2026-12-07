CC      = gcc
CFLAGS  = -O2 -Wall -Wextra -g
LDLIBS  = -lm

SRC     = src/main.c src/wav.c src/fft.c src/pitch.c src/output.c
OBJ     = $(SRC:.c=.o)
TARGET  = pitch

# default target: typing "make" builds the program
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

# how to turn any .c into a .o
src/%.o: src/%.c src/*.h
	$(CC) $(CFLAGS) -c $< -o $@

# run on a recording
run: $(TARGET)
	mkdir -p results
	./$(TARGET) data/voice.wav results/voice

# delete build files
clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: run clean
