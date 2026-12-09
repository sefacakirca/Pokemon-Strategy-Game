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
    int success;
    Player Player1;
    Player Player2;

    success= initialize(Types, &Moves,&moveCount,&Pokemons,&pokemonCount,&Player1,&Player2);
    if (success)
    {
        success = game(&Player1, &Player2);
    }
    freeMemory(Moves,Pokemons);
    return success ? EXIT_SUCCESS : EXIT_FAILURE;
}

void freeMemory(Move *moves, Pokemon *pokemons){
    free(moves);
    free(pokemons);
}