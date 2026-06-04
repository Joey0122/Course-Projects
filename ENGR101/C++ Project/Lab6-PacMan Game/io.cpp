/*
! ///////////////////////////////////////////////////////////////////////////////
! //////////////////////// DO NOT MODIFY ANY CODE BELOW! ////////////////////////
! ///////////////////////////////////////////////////////////////////////////////
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "lab6.h"

#ifdef _WIN32

#include <windows.h>
#endif // _WIN32

/*
 * This function prints the game grid with boundary,
 * and any message depending on game state.
 * Please make sure that, after any action is done,
 * game->state, game->score, and game->foodCount
 * are correctly updated.
 */
void PrintGame(Game *game)
{
    if (!game || !game->grid)
        return;

// You can delete this part if you want to see the previous outputs.
// If Windows, clear console.
#ifdef _WIN32
    system("cls");
#else

// Clears terminal screen.
#ifndef _ONLINE_JUDGE
    fflush(stdout);
    system("clear");
#endif

#endif

    printf(" ");
    for (int i = 0; i < game->columns; i++)
        printf("_");
    printf(" \n");

    for (int i = 0; i < game->rows; i++)
    {
        printf("|");
        for (int j = 0; j < game->columns; j++)
            printf("%c", game->grid[i][j]);
        printf("|\n");
    }
    printf("\\");
    for (int i = 0; i < game->columns; i++)
        printf("-");
    printf("/\n\n");

    switch (game->state)
    {
    case losing:
        printf("Pacman died! Your score: %d\n", game->score);
        break;
    case onGoing:
        printf("Score: %d\n", game->score);
        printf("There are %d foods remaining!\n", game->foodCount);
        printf("Pacman wants food! (control by w/a/s/d/i, confirm by Enter)\n\n");
        break;
    case winning:
        printf("Victory! Your score: %d\n", game->score);
        break;
    default:
        printf("ERROR: invalid game state!\n");
    }
}

void PlayGame(Game *game)
{

    PrintGame(game);

    while (true)
    {
        char input[127];
        input[0] = '\0';
        scanf("%[^\n]", input);
        getchar();
        Direction direction;
        switch (input[0])
        {
        case 'w':
        case 'W':
            direction = up;
            break;
        case 'a':
        case 'A':
            direction = left;
            break;
        case 's':
        case 'S':
            direction = down;
            break;
        case 'd':
        case 'D':
            direction = right;
            break;
        case 'i':
        case 'I':
            direction = idle;
            break;
        default:
            PrintGame(game);
            continue;
        }

        MovePacman(game, direction);

        if (game->state != onGoing)
        {
            break;
        }

        MoveGhosts(game);

        if (game->state != onGoing)
        {
            break;
        }
        PrintGame(game);
    }

    PrintGame(game);
    printf("Press Enter to exit.\n");
    EndGame(game);
    getchar();
}