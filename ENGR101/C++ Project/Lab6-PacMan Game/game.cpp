#include "lab6.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>



// declare PrintGame(Game* game); you don't need to do anything.
void PlayGame(Game *game);

/*
 * Creates a new game, with given rows and columns.
 * The top-left corner is at row 0 and column 0.
 * Boundary is not included in either rows or columns.
 * You should dynamically allocate space for a Game pointer,
 * i.e. dynamically allocate a 2-dimensional char grid,
 * and initialize any other value in your Game structure.
 * Return that pointer to the game you created.
 */
Game *NewGame(int rows, int columns) {
  Game *game = (Game *)malloc(sizeof(Game));
  game->rows = rows;
  game->columns = columns;
  game->foodCount = 0;
  game->score = 0;
  game->state = onGoing;
  game->pacManReadyFlag = 0;

  game->grid = (char **)malloc(rows * sizeof(char *));
  for (int i = 0; i < rows; i++) {
    game->grid[i] = (char *)malloc(columns * sizeof(char));
    for (int j = 0; j < columns; j++) {
      game->grid[i][j] = ' ';
    }
  }

  // initialize ghosts
  // game->ghostDetails.count = 0;
  memset(&game->ghostDetails, 0, sizeof(GhostDetails));

  return game;
}

/*
 * Verify whether the added elements are in valid positions, i.e. whether the
 * elements are in the grid.
 */
bool IsValidPos(Game *game, int r, int c) {
  if (r < 0 || r >= game->rows || c < 0 || c >= game->columns) {
    return false;
  }
  return true;
}

/*
 * Adds a wall to the game, at row = r, column = c.
 * Walls should be added only to an empty place.
 * After you successfully add a wall, return true.
 * Return false on failures.
 */
bool AddWall(Game *game, int r, int c) {
  if (!IsValidPos(game, r, c) || game->grid[r][c] != ' ') {
    return false;
  }
  game->grid[r][c] = '#';
  return true;
}

/*
 * Adds a food to the game, at row = r, column = c.
 * Foods should be added only to an empty place.
 * After you successfully add a food, return true.
 * Return false on failures.
 */
bool AddFood(Game *game, int r, int c) {
  if (!IsValidPos(game, r, c) || game->grid[r][c] != ' ') {
    return false;
  }
  game->grid[r][c] = '.';
  game->foodCount++;
  return true;
}

/*
 * Adds a Pacman to the game! At row = r, column = c.
 * If there is already a Pacman, return false.
 * Pacman should be added only to an empty place.
 * After you successfully add a Pacman, return true.
 * There's only one Pacman in the whole game
 * Return false on failures.
 */
bool AddPacman(Game *game, int r, int c) {
  if (game->pacManReadyFlag == 1) {
    return false;
  }

  if (!IsValidPos(game, r, c) || game->grid[r][c] != ' ') {
    return false;
  }

  for (int i = 0; i < game->rows; i++) {
    for (int j = 0; j < game->columns; j++) {
      if (game->grid[i][j] == 'C') {
        return false;
      }
    }
  }
  game->grid[r][c] = 'C';

  game->pacManReadyFlag = 1;

  return true;
}

/*
 * FOR PART A:
 * Moves Pacman in the given direction.
 * The direction will always be valid.
 * Pacman should stay still if this move
 * will let him hit a wall or boundaries.
 * No matter what move is performed, the
 * game score should decrease by 1.

 * FOR PART B:
 * Pacman is allowed to move onto a grid
 * with a ghost. In that case, Pacman loses,
 * and will not be able to eat the food
 * under that ghost, if any. Score should
 * still decrease by 1.
 */
void MovePacman(Game *game, Direction direction) {
  int r, c;

  // get Pacman's position
  for (int i = 0; i < game->rows; i++) {
    for (int j = 0; j < game->columns; j++) {
      if (game->grid[i][j] == 'C') {
        r = i;
        c = j;
      }
    }
  }
  // // 判断supeManMode有没有结束（是不是需要在吃豆之后判断？）
  // if (game->superManMode == 1) {
  //   if (game->superManSteps > 0) {
  //     game->superManSteps--;
  //   }

  //   if (game->superManSteps == 0) {
  //     game->superManMode = 0;
  //   }
  // }

  if (direction == up) {
    if (r > 0 && game->grid[r - 1][c] != '#') {
      if (game->grid[r - 1][c] == '.') {
        game->foodCount--;
        game->score += FOOD_SCORE;
      } else if (game->grid[r - 1][c] == 'o') {
        game->foodCount--;
        game->score += CAPSULE_SCORE;

        // How to deal with eating second capsules in superman mode?Solved,
        // Refresh it
        game->superManMode = 1;
        game->superManSteps = CAPSULE_DURATION + 1;

        // super man mode begin, let's change ghost's state
        if (game->ghostDetails.count > 0) {
          for (int i = 0; i < MAX_GHOSTS; i++) {
            if (game->ghostDetails.ghosts[i].flag == 1) {
              int row = game->ghostDetails.ghosts[i].row;
              int column = game->ghostDetails.ghosts[i].column;

              game->grid[row][column] = 'X';
            }
          }
        }
      } else if (game->grid[r - 1][c] == 'X') {
        // accumulate score for eating ghosts
        game->score += GHOST_SCORE;

        for (int i = 0; i < MAX_GHOSTS; i++) {
          if (game->ghostDetails.ghosts[i].flag == 1) {
            int row = game->ghostDetails.ghosts[i].row;
            int column = game->ghostDetails.ghosts[i].column;

            if (row == (r - 1) && column == c) {
              // if there is food under, eat it
              if (game->ghostDetails.ghosts[i].content == '.') {
                game->foodCount--;
                game->score += FOOD_SCORE;
              } else if (game->ghostDetails.ghosts[i].content == 'o') {
                game->foodCount--;
                game->score += CAPSULE_SCORE;

                // TODO: How to deal with eating second capsules in
                // supermanmode?
                game->superManMode = 1;
                game->superManSteps = CAPSULE_DURATION + 1;
              } else {
              }

              // destroy this ghost
              game->ghostDetails.ghosts[i].flag = 0;

              game->grid[row][column] = 'C';

              if (game->ghostDetails.count > 0) {
                game->ghostDetails.count -= 1;
              }

              break;
            }
          }
        }
      } else if (game->grid[r - 1][c] == '@') {
        game->state = losing;
      }

      // move Pacman
      game->grid[r][c] = ' ';
      game->grid[r - 1][c] = 'C';

      //补一下被吃的变成@
      if (game->state == losing) {
        game->grid[r - 1][c] = '@';
      }
    }
    game->score--;
  } else if (direction == down) {
    if (r < game->rows - 1 && game->grid[r + 1][c] != '#') {
      if (game->grid[r + 1][c] == '.') {
        game->foodCount--;
        game->score += FOOD_SCORE;
      } else if (game->grid[r + 1][c] == 'o') {
        game->foodCount--;
        game->score += CAPSULE_SCORE;

        // TODO: How to deal with eating second capsules in superman mode?
        game->superManMode = 1;
        game->superManSteps = CAPSULE_DURATION + 1;

        // super man mode begin, let's change ghost's state
        if (game->ghostDetails.count > 0) {
          for (int i = 0; i < MAX_GHOSTS; i++) {
            if (game->ghostDetails.ghosts[i].flag == 1) {
              int row = game->ghostDetails.ghosts[i].row;
              int column = game->ghostDetails.ghosts[i].column;
              game->grid[row][column] = 'X';
            }
          }
        }
      } else if (game->grid[r + 1][c] == 'X') {
        game->score += GHOST_SCORE;

        for (int i = 0; i < MAX_GHOSTS; i++) {
          if (game->ghostDetails.ghosts[i].flag == 1) {
            int row = game->ghostDetails.ghosts[i].row;
            int column = game->ghostDetails.ghosts[i].column;

            if (row == (r + 1) && column == c) {
              // if there is food, eat it
              if (game->ghostDetails.ghosts[i].content == '.') {
                game->foodCount--;
                game->score += FOOD_SCORE;
              } else if (game->ghostDetails.ghosts[i].content == 'o') {
                game->foodCount--;
                game->score += CAPSULE_SCORE;

                // TODO: How to deal with eating second capsules in superman
                // mode?
                game->superManMode = 1;
                game->superManSteps = CAPSULE_DURATION + 1;
              } else {
              }

              // destroy this ghost
              game->ghostDetails.ghosts[i].flag = 0;

              game->grid[row][column] = 'C';

              if (game->ghostDetails.count > 0) {
                game->ghostDetails.count -= 1;
              }

              break;
            }
          }
        }
      } else if (game->grid[r + 1][c] == '@') {
        game->state = losing;
      }

      // move Pacman
      game->grid[r][c] = ' ';
      game->grid[r + 1][c] = 'C';

      //补一下被吃的变成@
      if (game->state == losing) {
        game->grid[r + 1][c] = '@';
      }
    }
    game->score--;
  } else if (direction == left) {
    if (c > 0 && game->grid[r][c - 1] != '#') {
      if (game->grid[r][c - 1] == '.') {
        game->foodCount--;
        game->score += FOOD_SCORE;
      } else if (game->grid[r][c - 1] == 'o') {
        game->foodCount--;
        game->score += CAPSULE_SCORE;

        // TODO: How to deal with eating second capsules in superman mode?
        game->superManMode = 1;
        game->superManSteps = CAPSULE_DURATION + 1;

        // super man mode begin, let's change ghost's state
        if (game->ghostDetails.count > 0) {
          for (int i = 0; i < MAX_GHOSTS; i++) {
            if (game->ghostDetails.ghosts[i].flag == 1) {
              int row = game->ghostDetails.ghosts[i].row;
              int column = game->ghostDetails.ghosts[i].column;

              game->grid[row][column] = 'X';
            }
          }
        }
      } else if (game->grid[r][c - 1] == 'X') {
        game->score += GHOST_SCORE;

        for (int i = 0; i < MAX_GHOSTS; i++) {
          if (game->ghostDetails.ghosts[i].flag == 1) {
            int row = game->ghostDetails.ghosts[i].row;
            int column = game->ghostDetails.ghosts[i].column;

            if (row == r && column == (c - 1)) {
              // if there is food, eat it
              if (game->ghostDetails.ghosts[i].content == '.') {
                game->foodCount--;
                game->score += FOOD_SCORE;
              } else if (game->ghostDetails.ghosts[i].content == 'o') {
                game->foodCount--;
                game->score += CAPSULE_SCORE;

                // TODO: How to deal with eating second capsules in superman
                // mode?
                game->superManMode = 1;
                game->superManSteps = CAPSULE_DURATION + 1;
              } else {
              }

              // destroy this ghost
              game->ghostDetails.ghosts[i].flag = 0;

              game->grid[row][column] = 'C';

              if (game->ghostDetails.count > 0) {
                game->ghostDetails.count -= 1;
              }

              break;
            }
          }
        }
      } else if (game->grid[r][c - 1] == '@') {
        game->state = losing;
      }
      game->grid[r][c] = ' ';
      game->grid[r][c - 1] = 'C';

      //补一下被吃的变成@
      if (game->state == losing) {
        game->grid[r][c - 1] = '@';
      }
    }
    game->score--;
  } else if (direction == right) {
    if (c < game->columns - 1 && game->grid[r][c + 1] != '#') {
      if (game->grid[r][c + 1] == '.') {
        game->foodCount--;
        game->score += FOOD_SCORE;
      } else if (game->grid[r][c + 1] == 'o') {
        game->foodCount--;
        game->score += CAPSULE_SCORE;

        // TODO: How to deal with eating second capsules in superman mode?
        game->superManMode = 1;
        game->superManSteps = CAPSULE_DURATION + 1;

        // super man mode begin, let's change ghost's state
        if (game->ghostDetails.count > 0) {
          for (int i = 0; i < MAX_GHOSTS; i++) {
            if (game->ghostDetails.ghosts[i].flag == 1) {
              int row = game->ghostDetails.ghosts[i].row;
              int column = game->ghostDetails.ghosts[i].column;

              game->grid[row][column] = 'X';
            }
          }
        }
      } else if (game->grid[r][c + 1] == 'X') {
        game->score += GHOST_SCORE;

        for (int i = 0; i < MAX_GHOSTS; i++) {
          if (game->ghostDetails.ghosts[i].flag == 1) {
            int row = game->ghostDetails.ghosts[i].row;
            int column = game->ghostDetails.ghosts[i].column;

            if (row == r && column == (c + 1)) {
              // if there is food, eat it
              if (game->ghostDetails.ghosts[i].content == '.') {
                game->foodCount--;
                game->score += FOOD_SCORE;
              } else if (game->ghostDetails.ghosts[i].content == 'o') {
                game->foodCount--;
                game->score += CAPSULE_SCORE;

                // TODO: How to deal with eating second capsules in superman
                // mode?
                game->superManMode = 1;
                game->superManSteps = CAPSULE_DURATION + 1;
              } else {
              }

              // destroy this ghost
              game->ghostDetails.ghosts[i].flag = 0;

              game->grid[row][column] = 'C';

              if (game->ghostDetails.count > 0) {
                game->ghostDetails.count -= 1;
              }

              break;
            }
          }
        }
      } else if (game->grid[r][c + 1] == '@') {
        game->state = losing;
      }
      game->grid[r][c] = ' ';
      game->grid[r][c + 1] = 'C';
      //补一下被吃的变成@
      if (game->state == losing) {
        game->grid[r][c + 1] = '@';
      }
    }
    game->score--;
  } else if (direction == idle) {
    // TODO:
    game->score--;
  } else {
    // this code will never be executed.
    game->score--;
  }

  // 判断supeManMode有没有结束（是不是需要在吃豆之后判断？）
  if (game->superManMode == 1) {
    if (game->superManSteps > 0) {
      game->superManSteps--;
    }

    if (game->superManSteps == 0) {
      game->superManMode = 0;
    }
  }

  if (game->foodCount <= 0) {
    game->state = winning;
  }
}

/*
 * Adds a ghost to the game, at row = r, column = c, with given initial
 * direction. Ghosts can be added to an empty place or on a food. For the
 * latter case, the ghost will cover that food on display, represented also by
 * an '@', but that food should still exist, and that grid should display '.'
 * when the ghost leaves.
 */
bool AddGhost(Game *game, int r, int c, Direction direction) {
  if (!IsValidPos(game, r, c) || game->grid[r][c] == '#') {
    return false;
  }

  // 需要记忆coverstate
  game->ghostDetails.ghosts[game->ghostDetails.count].flag = 1;
  game->ghostDetails.ghosts[game->ghostDetails.count].row = r;
  game->ghostDetails.ghosts[game->ghostDetails.count].column = c;
  game->ghostDetails.ghosts[game->ghostDetails.count].content =
      game->grid[r][c];
  game->ghostDetails.ghosts[game->ghostDetails.count].direction = direction;
  game->ghostDetails.count += 1;
  game->grid[r][c] = '@';

  return true;
}

/*
 * Moves all ghosts in their own directions.
 * Ghosts should be moved one by one.
 * If a ghost would move onto a cell with food or a capsule,
 * it will cover the food or capsule in display.
 * If a ghost would bump into a wall, another ghost, or a boundary,
 * Its direction will reverse, and it will try to move in the new direction
 * immediately this turn. If it will bump into another wall/ghost/boundary, it
 * won't move for this turn, with its direction reversed.
 */
void MoveGhosts(Game *game) {
  // Determines whether ghosts should be represented by '@' or 'X'.
  if (game == NULL) {
    return;
  }

  if (game->superManMode == 1) {
    // They will be able to move on the same turn when Pacman eats a capsule,
    // but cannot move the next turn.
    if (game->ghostDetails.moveTurn == 0) {
      game->ghostDetails.moveTurn = 1;
    } else {
      game->ghostDetails.moveTurn = 0;
      return;
    }
    // if (((game->superManSteps) % 2) != 0) {
    //   return;
    // }
  }

  if (game->ghostDetails.count > 0) {
    char ghostIcon = '@';
    if (game->superManMode == 1) {
      ghostIcon = 'X';
    }

    for (int i = 0; i < MAX_GHOSTS; i++) {
      // move every ghost
      GhostInfo *pGhost = &game->ghostDetails.ghosts[i];

      int r = pGhost->row;
      int c = pGhost->column;
      char content = pGhost->content;
      Direction direction = pGhost->direction;

      if (pGhost->flag == 0) {
        // not a valid ghost, skip it
        continue;
      }

      if (direction == up) {
        if (r > 0 && game->grid[r - 1][c] != '#' &&
            game->grid[r - 1][c] != '@' && game->grid[r - 1][c] != 'X') {
          if (game->grid[r - 1][c] == 'C') {
            if (game->superManMode == 1) {
              game->score += GHOST_SCORE;
              pGhost->flag = 0;
              game->grid[r][c] = content;
              continue;
            }
            game->grid[r][c] = content;
            game->grid[r - 1][c] = '@';
            game->state = losing;
            return;
          }
          pGhost->content = game->grid[r - 1][c];
          game->grid[r - 1][c] = ghostIcon;
          game->grid[r][c] = content;
          pGhost->row = r - 1;
          // pGhost->direction = up;
        } else if (r < game->rows - 1 && game->grid[r + 1][c] != '#' &&
                   game->grid[r + 1][c] != '@' && game->grid[r + 1][c] != 'X') {
          if (game->grid[r + 1][c] == 'C') {
            if (game->superManMode == 1) {
              game->score += GHOST_SCORE;
              pGhost->flag = 0;
              game->grid[r][c] = content;
              continue;
            }
            game->grid[r][c] = content;
            game->grid[r + 1][c] = '@';
            game->state = losing;
            return;
          }
          pGhost->direction = down;
          pGhost->content = game->grid[r + 1][c];
          game->grid[r + 1][c] = ghostIcon;
          game->grid[r][c] = content;
          pGhost->row = r + 1;
        } else {
          pGhost->direction = down; //不动，只改变方向
        }
      } else if (direction == down) {
        if (r < game->rows - 1 && game->grid[r + 1][c] != '#' &&
            game->grid[r + 1][c] != '@' && game->grid[r + 1][c] != 'X') {
          if (game->grid[r + 1][c] == 'C') {
            if (game->superManMode == 1) {
              game->score += GHOST_SCORE;
              pGhost->flag = 0;
              game->grid[r][c] = content;
              continue;
            }
            game->grid[r][c] = content;
            game->grid[r + 1][c] = '@';
            game->state = losing;
            return;
          }
          pGhost->content = game->grid[r + 1][c];
          game->grid[r + 1][c] = ghostIcon;
          game->grid[r][c] = content;
          pGhost->row = r + 1;
          // pGhost->direction = down;
        } else if (r > 0 && game->grid[r - 1][c] != '#' &&
                   game->grid[r - 1][c] != '@' && game->grid[r - 1][c] != 'X') {
          if (game->grid[r - 1][c] == 'C') {
            if (game->superManMode == 1) {
              game->score += GHOST_SCORE;
              pGhost->flag = 0;
              game->grid[r][c] = content;
              continue;
            }
            game->grid[r][c] = content;
            game->grid[r - 1][c] = '@';
            game->state = losing;
            return;
          }
          pGhost->direction = up;
          pGhost->content = game->grid[r - 1][c];
          game->grid[r - 1][c] = ghostIcon;
          game->grid[r][c] = content;
          pGhost->row = r - 1;
        } else {
          pGhost->direction = up; //不动，只改变方向
        }
      } else if (direction == left) {
        if (c > 0 && game->grid[r][c - 1] != '#' &&
            game->grid[r][c - 1] != '@' && game->grid[r][c - 1] != 'X') {
          if (game->grid[r][c - 1] == 'C') {
            if (game->superManMode == 1) {
              game->score += GHOST_SCORE;
              pGhost->flag = 0;
              game->grid[r][c] = content;
              continue;
            }
            game->grid[r][c] = content;
            game->grid[r][c - 1] = '@';
            game->state = losing;
            return;
          }

          pGhost->content = game->grid[r][c - 1];
          game->grid[r][c - 1] = ghostIcon;
          game->grid[r][c] = content;
          pGhost->column = c - 1;
          // pGhost->direction = left;
        } else if (c < game->columns - 1 && game->grid[r][c + 1] != '#' &&
                   game->grid[r][c + 1] != '@' && game->grid[r][c + 1] != 'X') {
          if (game->grid[r][c + 1] == 'C') {
            if (game->superManMode == 1) {
              game->score += GHOST_SCORE;
              pGhost->flag = 0;
              game->grid[r][c] = content;
              continue;
            }
            game->grid[r][c] = content;
            game->grid[r][c + 1] = '@';
            game->state = losing;
            return;
          }
          pGhost->direction = right;
          pGhost->content = game->grid[r][c + 1];
          game->grid[r][c + 1] = ghostIcon;
          game->grid[r][c] = content;
          pGhost->column = c + 1;
        } else {
          pGhost->direction = right; //不动，只改变方向
        }
      } else if (direction == right) {
        if (c < game->columns - 1 && game->grid[r][c + 1] != '#' &&
            game->grid[r][c + 1] != '@' && game->grid[r][c + 1] != 'X') {
          if (game->grid[r][c + 1] == 'C') {
            if (game->superManMode == 1) {
              game->score += GHOST_SCORE;
              pGhost->flag = 0;
              game->grid[r][c] = content;
              continue;
            }
            game->grid[r][c] = content;
            game->grid[r][c + 1] = '@';
            game->state = losing;
            return;
          }
          pGhost->content = game->grid[r][c + 1];
          game->grid[r][c + 1] = ghostIcon;
          game->grid[r][c] = content;
          pGhost->column = c + 1;
          // pGhost->direction = right;
        } else if (c > 0 && game->grid[r][c - 1] != '#' &&
                   game->grid[r][c - 1] != '@' && game->grid[r][c - 1] != 'X') {
          if (game->grid[r][c - 1] == 'C') {
            if (game->superManMode == 1) {
              game->score += GHOST_SCORE;
              pGhost->flag = 0;
              game->grid[r][c] = content;
              continue;
            }
            game->grid[r][c] = content;
            game->grid[r][c - 1] = '@';
            game->state = losing;
            return;
          }
          pGhost->direction = left;
          pGhost->content = game->grid[r][c - 1];
          game->grid[r][c - 1] = ghostIcon;
          game->grid[r][c] = content;
          pGhost->column = c - 1;
        } else {
          pGhost->direction = left; //不动，只改变方向
        }
      }
    }
  }
}

/*
 * Adds a capsule to the game, at row = r, column = c.
 * Capsules should be added only to an empty place,
 * or added to a cell with food to upgrade that food.
 * After you successfully add a capsule, return true.
 * Return false on failures.
 *
 * Capsules will grant Pacman CAPSULE_SCORE = 50 and
 * CAPSULE_DURATION = 10 turns of superpower when eaten.
 *
 * When with superpower, scared ghosts will be displayed in 'x',
 * and will be unable to move every other turn.
 * (they can move on the turn when Pacman eats a capsule.)
 * When Pacman eats a scared ghost, it earns GHOST_SCORE = 200.
 *
 * Pacman's superpower activates immediately when it eats a
 * capsule, and counts down immediately after Pacman's turn,
 * starting from its next turn. In other words, Pacman's superpower
 * ends after 10 turns at the same moment of eating a capsule.
 */
bool AddCapsule(Game *game, int r, int c) {
  if (!IsValidPos(game, r, c) || game->grid[r][c] == '#' ||
      game->grid[r][c] == '@') {
    return false;
  }

  if (game->grid[r][c] == ' ') {
    game->grid[r][c] = 'o';
    game->foodCount++;
  } else if (game->grid[r][c] == '.') {
    game->grid[r][c] = 'o';
    // foodcount不变
  }

  return true;
}

/*
 * End the game by freeing anything you dynamically allocated.
 */
void EndGame(Game *game) {
  if (game != NULL) {
    if (game->grid != NULL) {
      for (int i = 0; i < game->rows; i++) {
        if (game->grid[i] != NULL) {
          free(game->grid[i]);
        }
      }

      free(game->grid);
    }

    free(game);
  }
}
