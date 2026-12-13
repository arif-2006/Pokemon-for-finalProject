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
#define ACTION_LEN 98

#define START_INDEX 1



#define BOARD_SIZE  10
#define EMPTY_CELL  '.'
#define P1_SYMBOL   '1'
#define P2_SYMBOL   '2'


#define ACTION_ATTACK 1
#define ACTION_CHANGE 2
#define ACTION_MOVE   3

#define MIN_STEP 1
#define MAX_STEP 3

#define STAB_BONUS 1.5
#define MAX_SEED 9999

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
int  calculateDistance(Position a, Position b);
void printBoard(Player *player1, Player *player2);
void initializeTypes(Type types[]);
int findTypeIndex(Type types[], const char name[]);
void initializeMoves(Type types[], Move **moves, int *moveCount);
void initializePokemons(Type types[], Move *moves, int moveCount, Pokemon **pokemons, int *pokemonCount);
void setupPlayer(Player *player, int playerNumber, Pokemon *pokemons,
                 int pokemonCount, int startX, int startY);
void initialize(Type types[], Move **moves, int *moveCount,
                Pokemon **pokemons, int *pokemonCount,
                Player *player1, Player *player2);

                void clearInputLine(void);
int readInt(const char prompt[], int min, int max);
int countAlive(Player *player);
int chooseAction(Player *player);
int chooseAttack(Player *player);
int chooseSwitch(Player *player);
Position chooseTarget(Player *player, Player *opponent);
void chooseDetails(Player *player, Player *opponent, int action,
                   int *choice, Position *target);
void appendText(char text[], const char source[]);
void appendNumber(char text[], int number);
void applySwitch(Player *player, int newIndex, char text[]);
void applyMove(Player *player, Player *opponent, Position target, char text[]);
int isFirstFaster(Player *player1, Player *player2);
double getEffect(Type *moveType, const char defenderType[]);
void applyDamage(Player *attacker, Player *defender, int moveIndex, char text[]);
void applyAttacks(Player *first, Player *second,
                  int firstAction, int secondAction,
                  int firstMove, int secondMove,
                  char firstText[], char secondText[]);
void replaceFainted(Player *player);
void playRound(Player *player1, Player *player2, RoundLog *log, int roundNumber);
void game(Player *player1, Player *player2);

void freeMemory(Move *moves, Pokemon *pokemons);

#endif