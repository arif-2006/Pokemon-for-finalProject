#ifndef POKEMON_H
#define POKEMON_H

#define TYPES_FILE "types.txt"
#define MOVES_FILE "moves.txt"
#define POKEMON_FILE "pokemon.txt"

#define NAME_LEN 30

#define TYPE_COUNT 18
#define ALL_TYPES_COUNT (TYPE_COUNT + 1)
#define NONE_INDEX TYPE_COUNT

#define NONE_NAME "None"
#define NO_TYPE_SYMBOL "-"

#define MOVES_PER_POKEMON 4

#define TEAM_SIZE 6

#define P1_START_X 0
#define P1_START_Y 4
#define P2_START_X 9
#define P2_START_Y 4

#define SPECIAL_RANGE 4
#define PHYSICAL_RANGE 2

#define SUMMARY_LEN 200

#define START_INDEX 1

typedef enum
{
    PHYSICAL,
    SPECIAL
} Category;

typedef struct
{
    char atkName[NAME_LEN];
    char defName[NAME_LEN];
    double multiplier;

} TypeEffect;

typedef struct
{
    char name[NAME_LEN];
    TypeEffect effects[ALL_TYPES_COUNT];

} Type;

typedef struct
{
    char name[NAME_LEN];
    Type type;
    Category category;
    double power;
    int range;
} Move;

typedef struct
{
    int x;
    int y;
} Position;

typedef struct
{
    char name[NAME_LEN];
    Type type[2];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[MOVES_PER_POKEMON];

} Pokemon;

typedef struct
{
    char name[NAME_LEN];
    Pokemon Pokemons[TEAM_SIZE];
    Position position;
    int currentIndex;
} Player;

typedef struct
{
    int roundNumber;
    char summary[SUMMARY_LEN];
} RoundLog;

void exitWithError(const char message[]);
void pickUniqueRandom(int choosen[], int howMany, int limit);
void initializeTypes(Type types[]);
int findTypeIndex(Type types[], const char name[]);
void initializeMoves(Type types[], Move **moves, int *moveCount);
void initializePokemons(Type types[], Move *moves, int moveCount, Pokemon **pokemons, int *pokemonCount);
void setupPlayer(Player *player, int playerNumber, Pokemon *pokemons,
                 int pokemonCount, int startX, int startY);
void initialize(Type types[], Move **moves, int *moveCount,
                Pokemon **pokemons, int *pokemonCount,
                Player *player1, Player *player2);

#endif