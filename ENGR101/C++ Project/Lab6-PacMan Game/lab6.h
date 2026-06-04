#ifndef __LAB6_H__
#define __LAB6_H__

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FOOD_SCORE 10
#define MAX_GHOSTS 30
#define CAPSULE_DURATION 10
#define CAPSULE_SCORE 50
#define GHOST_SCORE 200

typedef enum gameState { losing, onGoing, winning } GameState;

typedef enum direction { up, down, left, right, idle } Direction;
typedef struct ghost Ghost; // Forward declaration

typedef struct {
  int flag;            //* 0, inactivate; 1, activate; 2, other
  int row;             //* number of rows of the grid;
  int column;          //* number of columns of the grid;
  char content;        //* org content;
  Direction direction; //* direction of the ghost;
} GhostInfo;

typedef struct {
  int count;                    //* number of ghosts
  GhostInfo ghosts[MAX_GHOSTS]; //* ghosts details
  bool moveTurn;                //* 0, not move; 1, move;
} GhostDetails;

typedef struct game {
  // Part A
  char **grid;   //* a 2-dimensional array of characters to display the game;
  int rows;      //* number of rows of the grid;
  int columns;   //* number of columns of the grid;
  int foodCount; //* number of remaining food in the game;
  int score;     //* current score;
  GameState
      state; //* the state of the game, one of losing, onGoing, or winning.
  // Add more if needed
  int pacManReadyFlag; //* 0, not ready; 1, already;
  int superManMode;    //* 0, normal; 1, super;
  int superManSteps;   //* steps of super mode;
  GhostDetails ghostDetails;
} Game;

// Function prototypes, add more if needed
// For Part A
void PlayGame(Game *game);
Game *NewGame(int rows, int columns);
bool IsValidPos(Game *game, int r, int c);
bool AddWall(Game *game, int r, int c);
bool AddFood(Game *game, int r, int c);
bool AddPacman(Game *game, int r, int c);
void MovePacman(Game *game, Direction direction);
// For Part B
bool AddGhost(Game *game, int r, int c, Direction direction);
void MoveGhosts(Game *game);
bool AddCapsule(Game *game, int r, int c);

void EndGame(Game *game);

#endif