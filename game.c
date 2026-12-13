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

int readInt(const char prompt[], int min, int max)
{

    int value;
    int result;
    while (1)
    {
        printf("%s (%d - %d)", prompt, min, max);
        result = scanf("%d", &value);

        if (result == EOF)
        {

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

void appendText(char text[], const char source[])
{
    int end = 0;
    int i = 0;
    while (text[end] != '\0')
    {
        end++;
    }
    while (source[i] != '\0')
    {
        text[end] = source[i];
        end++;
        i++;
    }
    text[end] = '\0';
}

void appendNumber(char text[], int number)
{
    char digit[2] = "0";

    if (number >= 10)
    {
        appendNumber(text, number / 10);
    }
    digit[0] = '0' + number % 10;
    appendText(text, digit);
}

void applySwitch(Player *player, int newIndex, char text[])
{

    player->currentIndex = newIndex;
    strcpy(text, player->name);
    appendText(text, ": changed to ");
    appendText(text, player->Pokemons[newIndex].name);
    printf("%s\n", text);
}

void applyMove(Player *player, Player *opponent, Position target, char text[])
{
    if (calculateDistance(opponent->position, target) == 0)
    {
        strcpy(text, player->name);
        appendText(text, ": move cancelled");
    }
    else
    {
        player->position = target;
        strcpy(text, player->name);
        appendText(text, ": moved to (");
        appendNumber(text, target.x);
        appendText(text, ",");
        appendNumber(text, target.y);
        appendText(text, ")");
    }
    printf("%s\n", text);
}

int isFirstFaster(Player *player1, Player *player2)
{
    Pokemon *active1 = &player1->Pokemons[player1->currentIndex];
    Pokemon *active2 = &player2->Pokemons[player2->currentIndex];

    return active1->speed >= active2->speed;
}

double getEffect(Type *moveType, const char defenderType[])
{
    int i;

    for (i = 0; i < ALL_TYPES_COUNT; i++)
    {
        if (strcmp(moveType->effects[i].defName, defenderType) == 0)
        {
            return moveType->effects[i].multiplier;
        }
    }
    return 1.0;
}

void applyDamage(Player *attacker, Player *defender, int moveIndex, char text[])
{
    Pokemon *attackerPokemon = &attacker->Pokemons[attacker->currentIndex];
    Pokemon *defenderPokemon = &defender->Pokemons[defender->currentIndex];
    Move *move = &attackerPokemon->moves[moveIndex];
    int distance;
    int damage;
    double ratio;
    double effect;
    double stab;

    distance = calculateDistance(attacker->position, defender->position);
    if (distance > move->range)
    {
        printf("%s is out of range! (distance %d, range %d)\n",
               move->name, distance, move->range);
        strcpy(text, attacker->name);
        appendText(text, ": ");
        appendText(text, move->name);
        appendText(text, " missed");
        return;
    }

    if (move->category == PHYSICAL)
    {
        ratio = (double)attackerPokemon->attack / defenderPokemon->defense;
    }
    else
    {
        ratio = (double)attackerPokemon->spAtk / defenderPokemon->spDef;
    }

    effect = getEffect(&move->type, defenderPokemon->type[0].name) * getEffect(&move->type, defenderPokemon->type[1].name);

    stab = 1.0;
    if (strcmp(move->type.name, attackerPokemon->type[0].name) == 0 ||
        strcmp(move->type.name, attackerPokemon->type[1].name) == 0)
    {
        stab = STAB_BONUS;
    }

    damage = (int)(move->power * ratio * effect * stab);

    defenderPokemon->currentHP = defenderPokemon->currentHP - damage;

    if (defenderPokemon->currentHP < 0)
    {
        defenderPokemon->currentHP = 0;
    }

    printf("%s used %s: %d damage to %s (HP %d/%d)\n",
           attackerPokemon->name, move->name, damage, defenderPokemon->name,
           defenderPokemon->currentHP, defenderPokemon->maxHP);

    strcpy(text, attacker->name);
    appendText(text, ": ");
    appendText(text, move->name);
    appendText(text, " ");
    appendNumber(text, damage);
    appendText(text, " dmg");

    if (defenderPokemon->currentHP == 0)
    {
        printf("%s fainted!\n", defenderPokemon->name);
        appendText(text, ", target fainted");
    }
}

void applyAttacks(Player *first, Player *second,
                  int firstAction, int secondAction,
                  int firstMove, int secondMove,
                  char firstText[], char secondText[])
{
    if (firstAction == ACTION_ATTACK)
    {
        applyDamage(first, second, firstMove, firstText);
    }

    if (secondAction == ACTION_ATTACK)
    {
        if (second->Pokemons[second->currentIndex].currentHP > 0)
        {
            applyDamage(second, first, secondMove, secondText);
        }
        else
        {
            strcpy(secondText, second->name);
            appendText(secondText, ": could not attack");
        }
    }
}

void replaceFainted(Player *player)
{
    int i;
    int index;

    if (player->Pokemons[player->currentIndex].currentHP > 0)
    {
        return;
    }

    for (i = 1; i < TEAM_SIZE; i++)
    {
        index = (player->currentIndex + i) % TEAM_SIZE;
        if (player->Pokemons[index].currentHP > 0)
        {
            player->currentIndex = index;
            printf("%s sends out %s.\n", player->name,
                   player->Pokemons[index].name);
            return;
        }
    }
}

void playRound(Player *player1, Player *player2, RoundLog *log, int roundNumber)
{
    int action1, action2;
    int choice1 = 0, choice2 = 0;
    Position target1 = player1->position;
    Position target2 = player2->position;
    char text1[ACTION_LEN] = "";
    char text2[ACTION_LEN] = "";

    printf("\n========== Round %d ==========\n", roundNumber);
    printBoard(player1, player2);

    action1 = chooseAction(player1);
    action2 = chooseAction(player2);

    chooseDetails(player1, player2, action1, &choice1, &target1);
    chooseDetails(player2, player1, action2, &choice2, &target2);
    printf("\n");

    /* 4a. "Önce değişimler." */
    if (action1 == ACTION_CHANGE)
    {
        applySwitch(player1, choice1, text1);
    }
    if (action2 == ACTION_CHANGE)
    {
        applySwitch(player2, choice2, text2);
    }

    if (isFirstFaster(player1, player2))
    {
        if (action1 == ACTION_MOVE)
        {
            applyMove(player1, player2, target1, text1);
        }
        if (action2 == ACTION_MOVE)
        {
            applyMove(player2, player1, target2, text2);
        }
        applyAttacks(player1, player2, action1, action2,
                     choice1, choice2, text1, text2);
    }
    else
    {
        if (action2 == ACTION_MOVE)
        {
            applyMove(player2, player1, target2, text2);
        }
        if (action1 == ACTION_MOVE)
        {
            applyMove(player1, player2, target1, text1);
        }
        applyAttacks(player2, player1, action2, action1,
                     choice2, choice1, text2, text1);
    }

    replaceFainted(player1);
    replaceFainted(player2);

    log->roundNumber = roundNumber;
    strcpy(log->summary, text1);
    appendText(log->summary, " | ");
    appendText(log->summary, text2);
}

void game(Player *player1, Player *player2)
{

    RoundLog *history = NULL;
    RoundLog *temp;
    int roundCount = 0;
    int i;

    while (countAlive(player1) > 0 && countAlive(player2) > 0)
    {

        temp = realloc(history, (roundCount + 1) * sizeof(RoundLog));
        if (temp == NULL)
        {
            printf("Error: Memory allocation for battle history failed\n");
            free(history);
            return;
        }
        history = temp;

        playRound(player1, player2, &history[roundCount], roundCount + 1);
        roundCount++;
    }

    printf("\n========== Game Over ==========\n");
    if (countAlive(player1) > 0)
    {
        printf("Winner: %s\n", player1->name);
    }
    else
    {
        printf("Winner: %s\n", player2->name);
    }

    printf("\nBattle history:\n");
    for (i = 0; i < roundCount; i++)
    {
        printf("Round %d: %s\n", history[i].roundNumber, history[i].summary);
    }

    free(history);
}