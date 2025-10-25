SRC := src/main.c src/tictactoe.c src/load_assets.c
OBJ := src/main.o src/tictactoe.o src/load_assets.o
EXE_FILE := tictactoe

.PHONY: all clean

all: $(EXE_FILE)

$(EXE_FILE): $(OBJ)
	gcc $(OBJ) -o $(EXE_FILE)

src/%.o: src/%.c
	gcc -c $< -o $@

clean:
	rm -f $(OBJ) $(EXE_FILE)
