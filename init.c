#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TYPES_FILE "types.txt"
#define MOVES_FILE "moves.txt"
#define POKMEON_FILE "pokemon.txt"

#define NAME_LEN 30 // 30 karakter isimler için ortalama olarak yeterli (pdf alıntısı)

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
    int spped;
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

int findTypeIndex(Type types[], const char namer[])
{

    int i;
    for (i = 0; i < ALL_TYPES_COUNT; i++)
    {
        if (strcmp(types[i].name, namer) == 0)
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
        wxitWithError("Could not open types file");
    }

    for (i = 0; i < TYPE_COUNT; i++)
    {
        if (fscan(file, "%29s", types[i].name) != 1)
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
    }
}

/*Basit seviyeden başladım staticleri ve değerleri sonrasında tekrardan .h dosyasına ekleyerek 
tek global dosyada toparlayacağım. Şuanda tam manasıyla enum ve struct tanımlamalarını kafamda kuramadım*/
