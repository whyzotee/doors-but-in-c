build:
	gcc .\src\main.c -o doors_game.exe -I include -L lib -lraylib -lgdi32 -lwinmm
	./doors_game.exe