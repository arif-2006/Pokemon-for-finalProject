#include <stdio.h>
#include "pokemon.h"

int calculationDistance(Position a, Position b)
{

    int dx;
    int dy;

    dx = a.x - b.x;
    dy = a.y - b.y;

    if (dx < 0)
    {
        dx = -dx;
    }
    if (dy < 0)
    {
        dy = -dy;
    }

    return dx + dy;
}

void printBoard(Player *player1, Player *player2)
{

    char board[BOARD_SIZE][BOARD_SIZE];
    Pokemon *active1;
    Pokemon *active2;

    int row, col;

    for (row = 0; row < BOARD_SIZE; row++)
    {
        for (col = 0; col < BOARD_SIZE; col++)
        {
            board[row][col] = EMPTY_CELL;
        }
    }

    board[player1->position.y][player1->position.x] = P1_SYMBOL;
    board[player2->position.y][player2->position.x] = P2_SYMBOL;

    printf("\n   ");
    for (col = 0; col < BOARD_SIZE; col++)
    {
        printf(" %d", col);
    }
    printf("\n");

    for (row = 0; row < BOARD_SIZE; row++)
    {
        printf(" %d ", row);
        for (col = 0; col < BOARD_SIZE; col++)
        {
            printf(" %c", board[row][col]);
        }
        printf("\n");
    }

    active1 = &player1->Pokemons[player1->currentIndex];
    active2 = &player2->Pokemons[player2->currentIndex];

    printf("\n%s  HP %d/%d   (%d,%d)\n", player1->name, active1->name, active1->currentHP, active1->maxHP,
           player1->position.x, player1->position.y);
    printf("\n%s  HP %d/%d   (%d,%d)\n", player2->name, active2->name, active2->currentHP, active2->maxHP,
           player2->position.x, player2->position.y);

           printf("Distance: %d" , calculateDistance(player1->position , player2->position));
}