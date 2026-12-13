#include <stdlib.h>
#include "pokemon.h"

void freeMemory(Move *moves, Pokemon *pokemons)
{
    free(moves);
    free(pokemons);
}