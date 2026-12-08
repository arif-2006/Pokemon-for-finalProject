#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TYPES_FILE "types.txt"
#define MOVES_FILE "moves.txt"
#define POKEMON_FILE "pokemon.txt"

#define NAME_LEN 30

/* Bu alandaki sabitlerin tamamını pdfteki yönergeleri referans alarak yazdım*/
#define TYPE_COUNT 18
#define NONE_NAME "None"
#define ALL_TYPES_COUNT 18
#define NONE_INDEX TYPE_COUNT - 1
#define NO_TYPE_SYMBOL "-"
#define MOVES_PER_POKEMON 4
#define TEAM_SIZE 6
#define START_INDEX 1
#define P1_START_X 0
#define P1_START_Y 4
#define P2_START_X 9
#define P2_START_Y 4

#define PHYSICAL_RANGE 2
#define SPECIAL_RANGE 4

typedef enum
{
    PHYSICAL,
    SPECIAL

} Category;
/* Bunun mantığını kavrayamadım ancak txt dosyassı içerisinde physical 2 , special 4  şeklinde tanımlama yapılmış durumda
belki ileriki dosyaları yazarken anlayabilirim.
*/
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

// PDF'te değer null ise hata mesajı yazılır ve program sonlandırılır komutu için
void exitWithError(const char message[])
{

    printf("Error: %s\n", message);
    exit(1);
}
/*Bu bölüm genel seçimler için yazdıpım fonksiyon pokemonlar seçilirken howmany parametresi 6
hamle seçilirken homany paremetresi 4 olarcak*/
void pickUniqueRandom(int choosen[], int howMany, int limit)
{
    int i, j;
    int candidate;
    int isDuplicate;

    for (i = 0; i < howMany; i++)
    {
        do
        {
            candidate = rand() % limit;
            isDuplicate = 0;
            for (j = 0; j < i; j++)
            {
                if (choosen[j] == candidate)
                {
                    isDuplicate = 1;
                }
            }
        } while (isDuplicate == 1);
        choosen[i] = candidate;
    }
}

int findTypeIndex(Type types[], const char name[])
{

    int i;
    for (i = 0; i < ALL_TYPES_COUNT; i++)
    {
        if (strcmp(types[i].name, name) == 0)
        {
            return i;
        }
    }
    exitWithError("Type not found");
    return -1;
}

void initializeTypes(Type types[])
{
    FILE *file;
    int i, j;
    file = fopen(TYPES_FILE, "r");
    if (file == NULL)
    {
        exitWithError("Could not open types file");
    }

    for (i = 0; i < TYPE_COUNT; i++)
    {
        if (fscanf(file, "%29s", types[i].name) != 1)
        {
            fclose(file);
            exitWithError("Could not read type name");
        }

        for (j = 0; j < TYPE_COUNT; j++)
        {
            strcpy(types[i].effects[j].atkName, types[i].name);
            if (fscanf(file, "%29s %lf", types[i].effects[j].defName,
                       &types[i].effects[j].multiplier) != 2)
            {
                fclose(file);
                exitWithError("types.txt: an effect line could not be read.");
            }
        }
        strcpy(types[i].effects[NONE_INDEX].atkName, types[i].name);
        strcpy(types[i].effects[NONE_INDEX].defName, NONE_NAME);
        types[i].effects[NONE_INDEX].multiplier = 1.0;
    }
    fclose(file);

    strcpy(types[NONE_INDEX].name, NONE_NAME);
    for (j = 0; j < ALL_TYPES_COUNT; j++)
    {
        strcpy(types[NONE_INDEX].effects[j].atkName, NONE_NAME);
        strcpy(types[NONE_INDEX].effects[j].defName, types[j].name);
        types[NONE_INDEX].effects[j].multiplier = 1.0;
    }
}
/*Ad , tip , kategori güç tanımlamaları moves.txt dayanır
Burada kullanacağım diziler initialize içerisinde tanımlanacağı için adresleri
pointerlar ile düzenledim. Adres yapısından tam emin değilim hata alırsam düzenleme yapacağım.
*/
void initializeMoves(Type types[], Move **moves, int *moveCount)
{

    FILE *file;
    Move *list;
    char name[NAME_LEN];
    char typeName[NAME_LEN];
    char categoryName[NAME_LEN];
    double power;
    int count;
    int i;
    int typeIndex;

    file = fopen(MOVES_FILE, "r");
    if (file == NULL)
    {
        exitWithError("moves.txt could not open");
    }

    count = 0;
    while (fscanf(file, "%29s %29s %29s %lf",
                  name, typeName, categoryName, &power) == 4)
    {
        count++;
    }

    if (count == 0)
    {
        fclose(file);
        exitWithError("moves.txt is empty or has an invalid format");
    }

    list = malloc(count * sizeof(Move));
    if (list == NULL)
    {
        fclose(file);
        exitWithError("Memory allocation for moves failed");
    }
    fclose(file);
    file = fopen(MOVES_FILE, "r");
    if (file == NULL)
    {
        free(list);
        exitWithError("moves.txt could not be reopende");
    }

    for (i = 0; i < count; i++)
    {
        if (fscan(file, "%29s %29s %29s %lf",
                  name, typeName, categoryName, &power) != 4)
        {
            fclose(file);
            free(list);
            exitWithError("moves.txt: a line could not be read.");
        }

        strcpy(list[i].name, name);
        list[i].power = power;
        typeIndex = findTypeIndex(types, typeName);
        list[i].type = types[typeIndex];

        if (strcmp(categoryName, "Physical") == 0)
        {
            list[i].category = PHYSICAL;
            list[i].range = PHYSICAL_RANGE;
        }
        else if (strcmp(categoryName, "Special") == 0)
        {
            list[i].category = SPECIAL;
            list[i].range = SPECIAL_RANGE;
        }
        else
        {
            printf("Unknown category: %s (move: %s)\n", categoryName, name);
            fclose(file);
            free(list);
            exitWithError("moves.txt contains an unknown category.");
        }
    }
    fclose(file);
    *moves = list;
    *moveCount = count;
}

void initializePokemons(Type types[], Move *moves, int moveCount, Pokemon **pokemons, int *pokemonCount)
{
    FILE *file;
    Pokemon *list;
    char name[NAME_LEN];
    char typeName1[NAME_LEN];
    char typeName2[NAME_LEN];
    int maxHP, attack, defense, spAtk, spDef, speed;
    int count;
    int i;
    int typeIndex1, typeIndex2;
    int k;
    int typeIndex;
    int chosenMoves[MOVES_PER_POKEMON];

    file = fopen(POKEMON_FILE, "r");

    if (file == NULL)
    {
        exitWithError("pokemon.txt could not open");
    }

    count = 0;
    while (fscan(file, "%29s %29s %29s %d %d %d %d %d %d",
                 name, typeName1, typeName2, &maxHP, &attack, &defense, &spAtk, &spDef, &speed) == 9)
    {
        count++;
    }

    if (count == 0)
    {
        fclose(file);
        exitWithError("pokemon.txt is empty or has an invalid format");
    }
    fclose(file);
    file = fopen(POKEMON_FILE, "r");
    if (file == NULL)
    {
        free(list);
        exitWithError("pokemon.txt could not be reopened");
    }

    for (i = 0; i < count; i++)
    {
        if (scanf(file, "%29s %29s %29s %d %d %d %d %d %d",
                  name, typeName1, typeName2, &maxHP, &attack, &defense, &spAtk, &spDef, &speed) != 9)
        {
            fclose(file);
            free(list);
            exitWithError("pokemon.txt: a line could not be read.");
        }

        strcpy(list[i].name, name);

        typeIndex = findTypeIndex(types, typeName1);
        if (typeIndex == -1)
        {
            printf("Unknown type: %s pokemon:%s\n", typeName1, name);
            fclose(file);
            free(list);
            exitWithError("pokemon.txt contains an unknown type");
        }
        list[i].type[0] = types[typeIndex];

        if (strcmp(typeName2, NO_TYPE_SYMBOL) == 0)
        {

            typeIndex = NONE_INDEX;
        }
        else
        {
            typeIndex = findTypeIndex(types, typeName2);
            if (typeIndex == -1)
            {
                printf("Unknown type: %s pokemon:%s\n", typeName2, name);
                fclose(file);
                free(list);
                exitWithError("pokemon.txt contains an unknown type");
            }
        }
        list[i].type[1] = types[typeIndex];

        list[i].maxHP = maxHP;
        list[i].currentHP = maxHP;
        list[i].attack = attack;
        list[i].defense = defense;
        list[i].spAtk = spAtk;
        list[i].spDef = spDef;
        list[i].speed = speed;

        pickUniqueRandom(chosenMoves, MOVES_PER_POKEMON, moveCount);
        for (k = 0; k < MOVES_PER_POKEMON; k++)
        {
            list[i].moves[k] = moves[chosenMoves[k]];
        }
    }
    fclose(file);
    *pokemons = list;
    *pokemonCount = count;
}

void setupPlayer(Player *player, int playerNumber, Pokemon *pokemons,
                 int pokemonCount, int startX, int startY)
{

    int chosen[TEAM_SIZE];
    int i;

    printf("Enter a name for player%d: ", playerNumber);

    if (scanf("%29s", player->name) != 1)
    {
        if (playerNumber == 1)
        {
            strcpy(player->name, "Player1");
        }
        else
        {
            strcpy(player->name, "Player2");
        }
    }

    pickUniqueRandom(chosen, TEAM_SIZE, pokemonCount);
    for (i = 0; i < TEAM_SIZE; i++)
    {
        player->Pokemons[i] = pokemons[chosen[i]];
    }

    player->currentIndex = START_INDEX;
    player->position.x = startX;
    player->position.y = startY;
}
void initialize(Type types[], Move **moves, int *moveCount,
                Pokemon **pokemons, int *pokemonCount,
                Player *player1, Player *player2)
{
    // Main dosyasında tekrar tekrar rand sayı bulmak istemediğim için buraya çağırıyorum
    srand((unsigned int)time(NULL));

    initializeTypes(types);
    initializeMoves(types, moves, moveCount);

    if (moveCount < MOVES_PER_POKEMON)
    {
        free(*moves);
        exitWithError("Not enough moves to give each pokemon 4 different moves.");
    }

    initializePokemons(types, *moves, *moveCount, pokemons, pokemonCount);

    if (*pokemonCount < TEAM_SIZE)
    {
        free(*moves);
        free(*pokemons);
        exitWithError("Not  enough pokemon to build a team of 6");
    }

    setupPlayer(player1, 1, *pokemons, *pokemonCount, P1_START_X, P1_START_Y);
    setupPlayer(player2, 2, *pokemons, *pokemonCount, P2_START_X, P2_START_Y);
}

/*Basit seviyeden başladım staticleri ve değerleri sonrasında tekrardan .h dosyasına ekleyerek
tek global dosyada toparlayacağım. Şuanda tam manasıyla enum ve struct tanımlamalarını kafamda kuramadım*/
