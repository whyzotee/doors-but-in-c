build:
	gcc .\src\main.c -o door_game.exe -I include -L lib -lraylib -lgdi32 -lwinmm
	./game.exe