.RECIPEPREFIX = >

all:
>g++ -Wall -std=c++17 code/ChaosGame.cpp -o ChaosGame -lsfml-graphics -lsfml-window -lsfml-system

clean:
>rm -f ChaosGame