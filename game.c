#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pokemon.h"

void clearInputLine(void)
{
    char c;
    int result;

    do
    {
        result = scanf("%c", &c);
    } while (result == 1 && c != '\n');
}

int readInt(const char prompt[], int min ,int max){

    int value;
    int result;
    while(1){
        printf("%s (%d - %d)" , prompt , min , max );
        result = scanf("%d" , &value);


        if(result== EOF){

            exitWithError("Input ended before the game was finished");
        }
        clearInputLine();

              if (result == 1 && value >= min && value <= max)
        {
            return value;
        }
        printf("Invalid input, try again.\n");
    }
}

int countAlive(Player *player)
{
    int i;
    int count = 0;

    for (i = 0; i < TEAM_SIZE; i++)
    {
        if (player->Pokemons[i].currentHP > 0)
        {
            count++;
        }
    }
    return count;
}


int chooseAction(Player *player)
{
    int action;

    printf("\n%s, choose an action:\n", player->name);
    printf("  1) Attack\n  2) Change Pokemon\n  3) Move\n");

    while (1)
    {
        action = readInt("Action", ACTION_ATTACK, ACTION_MOVE);

        if (action == ACTION_CHANGE && countAlive(player) < 2)
        {
            printf("No other Pokemon can fight, choose another action.\n");
        }
        else
        {
            return action;
        }
    }
}

int chooseAttack(Player *player)
{
    Pokemon *active = &player->Pokemons[player->currentIndex];
    int i;

    printf("\n%s, choose a move for %s:\n", player->name, active->name);
    for (i = 0; i < MOVES_PER_POKEMON; i++)
    {
        printf("  %d) %s  %s  power %.0f  range %d\n", i + 1,
               active->moves[i].name, active->moves[i].type.name,
               active->moves[i].power, active->moves[i].range);
    }
    return readInt("Move", 1, MOVES_PER_POKEMON) - 1;
}

int chooseSwitch(Player *player)
{
    int i;
    int index;

    printf("\n%s, choose a Pokemon:\n", player->name);
    for (i = 0; i < TEAM_SIZE; i++)
    {
        if (player->Pokemons[i].currentHP > 0 && i != player->currentIndex)
        {
            printf("  %d) %s  HP %d/%d\n", i + 1, player->Pokemons[i].name,
                   player->Pokemons[i].currentHP, player->Pokemons[i].maxHP);
        }
    }

    while (1)
    {
        index = readInt("Pokemon", 1, TEAM_SIZE) - 1;

        if (index == player->currentIndex)
        {
            printf("This Pokemon is already active.\n");
        }
        else if (player->Pokemons[index].currentHP <= 0)
        {
            printf("This Pokemon has fainted.\n");
        }
        else
        {
            return index;
        }
    }
}

Position chooseTarget(Player *player, Player *opponent)
{
    Position target;
    int distance;

    printf("\n%s, choose a target cell (now at %d,%d):\n", player->name,
           player->position.x, player->position.y);

    while (1)
    {
    
        target.x = readInt("x", 0, BOARD_SIZE - 1);
        target.y = readInt("y", 0, BOARD_SIZE - 1);
        distance = calculateDistance(player->position, target);

        if (calculateDistance(opponent->position, target) == 0)
        {
            printf("The opponent is on that cell.\n");
        }
        else if (distance < MIN_STEP || distance > MAX_STEP)
        {
            printf("Distance must be %d-%d, yours is %d.\n",
                   MIN_STEP, MAX_STEP, distance);
        }
        else
        {
            return target;
        }
    }
}


void chooseDetails(Player *player, Player *opponent, int action,
                   int *choice, Position *target)
{
    if (action == ACTION_ATTACK)
    {
        *choice = chooseAttack(player);
    }
    else if (action == ACTION_CHANGE)
    {
        *choice = chooseSwitch(player);
    }
    else
    {
        *target = chooseTarget(player, opponent);
    }
}

    
    
