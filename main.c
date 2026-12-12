#include <stdlib.h>
#include "pkmn.h"

/*
    Bugün main dosyasımızı kuracağız birde konuyu izler .h dosyasını yazmaya başlarım. Ama ne zaman söz veremiyorum.
*/

int main(){
    Type Types[TYPE_COUNT];
    Move *Moves = NULL;
    Pokemon *Pokemons = NULL;
    int moveCount;
    int pokemonCount;
    Player Player1;
    Player Player2;

    if (initialize(Types, &Moves,&moveCount,&Pokemons,&pokemonCount,&Player1,&Player2))
    {
        game(&Player1, &Player2);
    }
    freeMemory(Moves,Pokemons);
    return 0;
}

void freeMemory(Move *moves, Pokemon *pokemons){
    free(moves);
    free(pokemons);
}