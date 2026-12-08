#include <stdlib.h>
#include "pokemon.h"

int main(void){

    Type types[ALL_TYPES_COUNT];
    Move *moves = NULL ;
    int moveCount = 0;
    Pokemon *pokemons;
    int pokemonCount = 0;
    Player player1;
    Player player2;



    initialize(types , &moves , &moveCount , &pokemons , &pokemonCount,
        &player1,&player2);

        return 0;
}